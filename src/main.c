#include "config.h"
#include "fleet.h"
#include "shared_memory.h"

#include <stdio.h>
#include <stdlib.h>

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

    printf("\nID pamięci dzielonej: %d\n", shm_id);
    printf("\n\n------- %s -------\n", "Flota");

    fleet_init(&state->fleet, config.seed);
    fleet_print(&state->fleet);

    int detach_result = ipc_detach_shared_memory(state);
    int remove_result = ipc_remove_shared_memory(shm_id);

    if (detach_result == -1 || remove_result == -1)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}