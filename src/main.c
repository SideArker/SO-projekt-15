#include "config.h"
#include "fleet.h"
#include "shared_memory.h"
#include "semaphores.h"
#include "message_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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

    int shm_id = ipc_create_shared_memory();

    if (shm_id == -1)
    {
        return EXIT_FAILURE;
    }

    SharedState *state = ipc_attach_shared_memory(shm_id);

    if (state == NULL)
    {
        ipc_remove_shared_memory(shm_id);
        return EXIT_FAILURE;
    }

    int sem_id = ipc_create_semaphore();

    if (sem_id == -1)
    {
        ipc_detach_shared_memory(state);
        ipc_remove_shared_memory(shm_id);
        return EXIT_FAILURE;
    }

    int queue_id = ipc_create_message_queue();

    if (queue_id == -1)
    {
        ipc_remove_semaphore(sem_id);
        ipc_detach_shared_memory(state);
        ipc_remove_shared_memory(shm_id);
        return EXIT_FAILURE;
    }

    printf("\nID pamięci dzielonej: %d\n", shm_id);
    printf("ID semafora: %d\n", sem_id);
    printf("ID kolejki komunikatów: %d\n", queue_id);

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

        Message message = { 0 };
        message.mtype = 1;
        message.type = MESSAGE_PING;
        message.sender_pid = getpid();

        Message received = { 0 };

        if (ipc_send_message(queue_id, &message) == -1 ||
            ipc_receive_message(queue_id, &received, message.mtype) == -1)
        {
            status = EXIT_FAILURE;
        }
        else if (received.type != MESSAGE_PING || received.sender_pid != message.sender_pid)
        {
            fprintf(stderr, "Nieprawidłowy komunikat.\n");
            status = EXIT_FAILURE;
        }
        else
        {
            printf("\nOdebrano komunikat PING od PID: %d\n", (int)received.sender_pid);
        }
    }

    // usuwanie zasobów systemowych
    if (ipc_remove_message_queue(queue_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (ipc_remove_semaphore(sem_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (ipc_detach_shared_memory(state) == -1)
    {
        status = EXIT_FAILURE;
    }

    if (ipc_remove_shared_memory(shm_id) == -1)
    {
        status = EXIT_FAILURE;
    }

    return status;
}