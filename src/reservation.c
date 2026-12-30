#include "shared_memory.h"
#include "logger.h"
#include "utils.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        report_error("Nieprawidłowe argumenty procesu rezerwacji.");
        return EXIT_FAILURE;
    }

    int shm_id = parse_argument(argv[1]);

    if (shm_id < 0)
    {
        return EXIT_FAILURE;
    }

    SharedState *state = ipc_attach_shared_memory(shm_id);

    if (state == NULL)
    {
        return EXIT_FAILURE;
    }

    int sem_id = state->sem_id;
    int queue_id = state->queue_id;
    int log_sem_id = state->log_sem_id;

    if (ipc_detach_shared_memory(state) == -1)
    {
        return EXIT_FAILURE;
    }

    char message[128];
    snprintf(message, sizeof(message), "shm_id=%d sem_id=%d queue_id=%d", shm_id, sem_id, queue_id);

    if (logger_log(log_sem_id, "RESERVATION", "START", message) == -1)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}