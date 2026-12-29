#include <stdio.h>
#include "config.h"
#include "shared_memory.h"
#include "semaphores.h"
#include "message_queue.h"

#include <stdlib.h>
#include <unistd.h>
#include "utils.h"
#include "logger.h"
#include "errors.h"

int main(int argc, char *argv[])
{
    if (argc != 6)
    {
        report_error("Nieprawidłowe argumenty pracownika.");
        return EXIT_FAILURE;
    }

    int shm_id = parse_argument(argv[1]);
    int sem_id = parse_argument(argv[2]);
    int queue_id = parse_argument(argv[3]);
    int log_sem_id = parse_argument(argv[4]);
    int branch = parse_argument(argv[5]);

    if (shm_id < 0 || sem_id < 0 || queue_id < 0 || log_sem_id < 0 || branch < 0)
    {
        return EXIT_FAILURE;
    }

    if (branch < 1 || branch > BRANCH_COUNT)
    {
        report_error("Nieprawidłowy numer punktu.");
        return EXIT_FAILURE;
    }

    SharedState *state = ipc_attach_shared_memory(shm_id);

    if (state == NULL)
    {
        return EXIT_FAILURE;
    }

    if (ipc_lock_semaphore(sem_id) == -1)
    {
        ipc_detach_shared_memory(state);
        return EXIT_FAILURE;
    }

    // Liczba pojazdów w punkcie pracownika
    int total = 0;

    for (int i = 0; i < state->fleet.vehicle_count; i++)
    {
        if (state->fleet.vehicles[i].branch == branch)
        {
            total++;
        }
    }

    int status = EXIT_SUCCESS;

    if (ipc_unlock_semaphore(sem_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (ipc_detach_shared_memory(state) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (status == EXIT_FAILURE)
    {
        return status;
    }

    char msg[64];
    snprintf(msg, sizeof(msg), "branch=W%d vehicles=%d", branch, total);

    if (logger_log(log_sem_id, "WORKER", "START", msg) == -1)
    {
        return EXIT_FAILURE;
    }

    Message message = { 0 };
    message.mtype = getpid();
    message.type = MESSAGE_PING;
    message.sender_pid = getpid();

    if (ipc_send_message(queue_id, &message) == -1)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}