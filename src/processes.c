#include "processes.h"
#include "config.h"
#include "message_queue.h"
#include "logger.h"
#include "errors.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/msg.h>

static pid_t start_process(char *program, int shm_id, char *branch_arg)
{
    char shm_arg[16];

    snprintf(shm_arg, sizeof(shm_arg), "%d", shm_id);

    char *argv[] = { program, shm_arg, branch_arg, NULL };

    pid_t pid = fork();

    if (pid == -1)
    {
        report_sys_error("Nie udało się utworzyć procesu");
    }
    else if (pid == 0)
    {
        execv(program, argv);

        report_sys_error(program);
        _exit(EXIT_FAILURE);
    }

    return pid;
}

static pid_t start_role(char *program, int shm_id)
{
    return start_process(program, shm_id, NULL);
}

static pid_t start_worker(int shm_id, int branch)
{
    char branch_arg[16];

    snprintf(branch_arg, sizeof(branch_arg), "%d", branch);

    return start_process(WORKER_PATH, shm_id, branch_arg);
}

static int wait_for_process(pid_t pid)
{
    if (pid <= 0)
    {
        return -1;
    }

    int status;

    while (waitpid(pid, &status, 0) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        report_sys_error("Błąd waitpid");
        return -1;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS)
    {
        char msg[64];
        snprintf(msg, sizeof(msg), "Proces %d zakończył się błędem.", (int)pid);
        report_error(msg);
        return -1;
    }

    return 0;
}

static int wait_for_processes(const pid_t *pids, int count)
{
    int status = EXIT_SUCCESS;

    for (int i = 0; i < count; i++)
    {
        if (wait_for_process(pids[i]) == -1)
        {
            status = EXIT_FAILURE;
        }
    }

    return status;
}

int start_processes(int shm_id, int log_sem_id, int queue_id)
{
    pid_t workers[BRANCH_COUNT];

    fflush(stdout);

    // Uruchomienie głównych procesów
    pid_t manager_pid = start_role(MANAGER_PATH, shm_id);
    pid_t reservation_pid = start_role(RESERVATION_PATH, shm_id);
    pid_t cashier_pid = start_role(CASHIER_PATH, shm_id);

    // Testowy start klienta
    pid_t client_pid = start_role(CLIENT_PATH, shm_id);

    // Uruchomienie pracowników
    for (int i = 0; i < BRANCH_COUNT; i++)
    {
        workers[i] = start_worker(shm_id, i + 1);
    }

    // Oczekiwanie na zakończenie głównych procesów
    pid_t base_pids[] = { manager_pid, reservation_pid, cashier_pid, client_pid };
    int status = wait_for_processes(base_pids, (int)(sizeof(base_pids) / sizeof(base_pids[0])));

    // Oczekiwanie na pracowników i odbieranie komunikatów
    for (int i = 0; i < BRANCH_COUNT; i++)
    {
        if (wait_for_process(workers[i]) == -1)
        {
            status = EXIT_FAILURE;
            continue;
        }

        Message received = { 0 };

        if (ipc_receive_message(queue_id, &received, workers[i], IPC_NOWAIT) == -1 ||
            received.type != MESSAGE_PING || received.sender_pid != workers[i])
        {
            status = EXIT_FAILURE;
        }
        else
        {
            char message[64];
            snprintf(message, sizeof(message), "sender_pid=%d", (int)workers[i]);
            logger_log(log_sem_id, "MAIN", "PING_OK", message);
        }
    }

    return status;
}