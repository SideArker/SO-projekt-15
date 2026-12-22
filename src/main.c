#include "config.h"
#include "fleet.h"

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


    printf("\n\n------- %s -------\n", "Flota");

    Fleet fleet;

    fleet_init(&fleet, config.seed);
    fleet_print(&fleet);

    return EXIT_SUCCESS;
}