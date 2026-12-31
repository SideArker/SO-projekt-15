#include "processes.h"
#include "message_queue.h"
#include "logger.h"
#include "utils.h"
#include "errors.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <unistd.h>

static pid_t start_process(char *program, int shm_id, char *arg1, char *arg2)
{
    char shm_arg[16];

    snprintf(shm_arg, sizeof(shm_arg), "%d", shm_id);

    char *argv[] = { program, shm_arg, arg1, arg2, NULL };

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
    return start_process(program, shm_id, NULL, NULL);
}

static pid_t start_worker(int shm_id, int branch)
{
    char branch_arg[16];

    snprintf(branch_arg, sizeof(branch_arg), "%d", branch);

    return start_process(WORKER_PATH, shm_id, branch_arg, NULL);
}

static pid_t start_client(int shm_id, int client_id, unsigned int seed)
{
    char id_arg[16];
    char seed_arg[16];

    snprintf(id_arg, sizeof(id_arg), "%d", client_id);
    snprintf(seed_arg, sizeof(seed_arg), "%u", seed);

    return start_process(CLIENT_PATH, shm_id, id_arg, seed_arg);
}

// Zbiera jeden zakończony proces potomny
static int reap_one(const pid_t *services, int service_count, int *service_ok, int *remaining_services, int *active_clients, int options, int *run_status)
{
    // Bez dzieci waitpid zwraca ECHILD zamiast 0
    if (*remaining_services == 0 && *active_clients == 0)
    {
        return 0;
    }

    int wait_status;
    pid_t pid;

    while ((pid = waitpid(-1, &wait_status, options)) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        report_sys_error("Błąd waitpid");
        *run_status = EXIT_FAILURE;
        return -1;
    }

    if (pid == 0)
    {
        return 0;
    }

    int ok = WIFEXITED(wait_status) && WEXITSTATUS(wait_status) == EXIT_SUCCESS;

    if (!ok)
    {
        char msg[64];
        snprintf(msg, sizeof(msg), "Proces %d zakończył się błędem.", (int)pid);
        report_error(msg);
        *run_status = EXIT_FAILURE;
    }

    for (int i = 0; i < service_count; i++)
    {
        if (services[i] == pid)
        {
            service_ok[i] = ok;
            (*remaining_services)--;
            return 1;
        }
    }

    (*active_clients)--;
    return 1;
}

int start_processes(int shm_id, int log_sem_id, int queue_id, const Config *config)
{
    pid_t services[3 + BRANCH_COUNT];
    int service_ok[3 + BRANCH_COUNT] = { 0 };
    int service_count = 3 + BRANCH_COUNT;
    int remaining_services = 0;
    int active_clients = 0;
    int status = EXIT_SUCCESS;

    fflush(stdout);
    srand(config->seed);

    // Uruchomienie głównych procesów
    services[0] = start_role(MANAGER_PATH, shm_id);
    services[1] = start_role(RESERVATION_PATH, shm_id);
    services[2] = start_role(CASHIER_PATH, shm_id);

    // Uruchomienie pracowników
    for (int i = 0; i < BRANCH_COUNT; i++)
    {
        services[3 + i] = start_worker(shm_id, i + 1);
    }

    for (int i = 0; i < service_count; i++)
    {
        if (services[i] > 0)
        {
            remaining_services++;
        }
        else
        {
            status = EXIT_FAILURE;
        }
    }

    // Generowanie klientów w losowych odstępach z limitem max_active
    for (int i = 0; i < config->clients; i++)
    {
        while (reap_one(services, service_count, service_ok, &remaining_services, &active_clients, WNOHANG, &status) == 1)
        {
        }

        while (active_clients >= config->max_active)
        {
            if (reap_one(services, service_count, service_ok, &remaining_services, &active_clients, 0, &status) <= 0)
            {
                break;
            }
        }

        unsigned int client_seed = (unsigned int)rand();
        pid_t client_pid = start_client(shm_id, i + 1, client_seed);

        if (client_pid > 0)
        {
            active_clients++;
        }
        else
        {
            status = EXIT_FAILURE;
        }

        if (i + 1 < config->clients)
        {
            sleep_ms(random_range(CLIENT_SPAWN_MIN_MS, CLIENT_SPAWN_MAX_MS));
        }
    }

    // Oczekiwanie na resztę uruchomionych procesów
    while (remaining_services > 0 || active_clients > 0)
    {
        if (reap_one(services, service_count, service_ok, &remaining_services, &active_clients, 0, &status) <= 0)
        {
            break;
        }
    }

    // Odbiór komunikatów PING od poprawnie zakończonych pracowników
    for (int i = 0; i < BRANCH_COUNT; i++)
    {
        pid_t worker_pid = services[3 + i];

        if (!service_ok[3 + i])
        {
            status = EXIT_FAILURE;
            continue;
        }

        Message received = { 0 };

        if (ipc_receive_message(queue_id, &received, worker_pid, IPC_NOWAIT) == -1 ||
            received.type != MESSAGE_PING || received.sender_pid != worker_pid)
        {
            status = EXIT_FAILURE;
        }
        else
        {
            char message[64];
            snprintf(message, sizeof(message), "sender_pid=%d", (int)worker_pid);
            logger_log(log_sem_id, "MAIN", "PING_OK", message);
        }
    }

    return status;
}