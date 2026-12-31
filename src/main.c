#include "config.h"
#include "fleet.h"
#include "shared_memory.h"
#include "semaphores.h"
#include "message_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include "processes.h"
#include "logger.h"

static int cleanup_ipc(int shm_id, SharedState *state, int sem_id, int log_sem_id, int queue_id)
{
    int status = EXIT_SUCCESS;

    if (queue_id != -1 && ipc_remove_message_queue(queue_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (log_sem_id != -1 && ipc_remove_semaphore(log_sem_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (sem_id != -1 && ipc_remove_semaphore(sem_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (state != NULL && ipc_detach_shared_memory(state) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (shm_id != -1 && ipc_remove_shared_memory(shm_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    return status;
}

int main(int argc, char *argv[])
{
    Config config;

    ConfigResult result = config_parse(&config, argc, argv);

    if (result == CONFIG_HELP) {
        config_print_usage(argv[0]);
        return EXIT_SUCCESS;
    }

    if (result == CONFIG_ERROR) {
        return EXIT_FAILURE;
    }

    printf("\n\n------- %s -------\n", "Konfiugaracja floty");
    config_print(&config);

    int shm_id = -1;
    SharedState *state = NULL;
    int sem_id = -1;
    int queue_id = -1;
    int log_sem_id = -1;

    shm_id = ipc_create_shared_memory();

    if (shm_id == -1)
    {
        return EXIT_FAILURE;
    }

    state = ipc_attach_shared_memory(shm_id);

    if (state == NULL)
    {
        cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id);
        return EXIT_FAILURE;
    }

    sem_id = ipc_create_semaphore();

    if (sem_id == -1)
    {
        cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id);
        return EXIT_FAILURE;
    }

    queue_id = ipc_create_message_queue();

    if (queue_id == -1)
    {
        cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id);
        return EXIT_FAILURE;
    }

    log_sem_id = ipc_create_semaphore();

    if (log_sem_id == -1)
    {
        cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id);
        return EXIT_FAILURE;
    }

    if (logger_init() == -1)
    {
        cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id);
        return EXIT_FAILURE;
    }

    // Zapisane przed fork()
    state->sem_id = sem_id;
    state->log_sem_id = log_sem_id;
    state->queue_id = queue_id;

    printf("\nID pamięci dzielonej: %d\n", shm_id);
    printf("ID semafora: %d\n", sem_id);
    printf("ID kolejki komunikatów: %d\n", queue_id);
    printf("ID semafora logów: %d\n", log_sem_id);

    int status = EXIT_SUCCESS;

    if (ipc_lock_semaphore(sem_id) == -1)
    {
        status = EXIT_FAILURE;
    }
    else
    {
        // inicjalizacja floty w semaforze
        fleet_init(&state->fleet, config.seed);

        if (ipc_unlock_semaphore(sem_id) == -1)
        {
            status = EXIT_FAILURE;
        }
    }

    if (status == EXIT_SUCCESS)
    {
        printf("\n\n------- %s -------\n", "Flota");
        fleet_print(&state->fleet);

        char message[128];
        snprintf(message, sizeof(message), "shm_id=%d sem_id=%d queue_id=%d log_sem_id=%d", shm_id, sem_id, queue_id, log_sem_id);
        logger_log(log_sem_id, "MAIN", "START", message);

        status = start_processes(shm_id, log_sem_id, queue_id, &config);

        snprintf(message, sizeof(message), "status=%d", status);
        logger_log(log_sem_id, "MAIN", "END", message);
    }

    // usuwanie zasobów systemowych
    if (cleanup_ipc(shm_id, state, sem_id, log_sem_id, queue_id) == EXIT_FAILURE)
    {
        status = EXIT_FAILURE;
    }

    return status;
}