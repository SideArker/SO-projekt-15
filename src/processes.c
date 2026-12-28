#include "processes.h"
#include "config.h"
#include "message_queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>
#include <sys/msg.h>

static pid_t start_process(char *program, int shm_id, int sem_id, int queue_id, char *branch_arg)
{
    char shm_arg[16];
    char sem_arg[16];
    char queue_arg[16];

    // Zamiana ID IPC na stringi (pewnie jest jakis lepszy sposób na)
    snprintf(shm_arg, sizeof(shm_arg), "%d", shm_id);
    snprintf(sem_arg, sizeof(sem_arg), "%d", sem_id);
    snprintf(queue_arg, sizeof(queue_arg), "%d", queue_id);

    // Argumenty dla procesu
    char *argv[] = { program, shm_arg, sem_arg, queue_arg, branch_arg, NULL };

    pid_t pid = fork();

    if (pid == -1)
    {
        perror("Nie udało się utworzyć procesu");
    }
    else if (pid == 0)
    {
        execv(program, argv);

        perror(program);
        _exit(EXIT_FAILURE);
    }

    return pid;
}

static pid_t start_worker(int shm_id, int sem_id, int queue_id, int branch)
{
    char branch_arg[16];

    snprintf(branch_arg, sizeof(branch_arg), "%d", branch);

    return start_process(WORKER_PATH, shm_id, sem_id, queue_id, branch_arg);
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

        perror("Błąd waitpid");
        return -1;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS)
    {
        fprintf(stderr, "Proces %d zakończył się błędem.\n", (int)pid);
        return -1;
    }

    return 0;
}

int start_processes(int shm_id, int sem_id, int queue_id)
{
    pid_t workers[BRANCH_COUNT];
    int status = EXIT_SUCCESS;

    fflush(stdout);

    // Uruchomienie głównych procesów
    pid_t manager_pid = start_process(MANAGER_PATH, shm_id, sem_id, queue_id, NULL);
    pid_t reservation_pid = start_process(RESERVATION_PATH, shm_id, sem_id, queue_id, NULL);
    pid_t cashier_pid = start_process(CASHIER_PATH, shm_id, sem_id, queue_id, NULL);

    // Uruchomienie pracowników
    for (int i = 0; i < BRANCH_COUNT; i++)
    {
        workers[i] = start_worker(shm_id, sem_id, queue_id, i + 1);
    }

    // Oczekiwanie na zakończenie głównych procesów
    if (wait_for_process(manager_pid) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (wait_for_process(reservation_pid) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (wait_for_process(cashier_pid) == -1)
    {
        status = EXIT_FAILURE;
    }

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
            printf("Odebrano PING od PID: %d\n", (int)workers[i]);
        }
    }

    return status;
}