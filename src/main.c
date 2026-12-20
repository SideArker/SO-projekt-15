#include "config.h"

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

    config_print(&config);

    return EXIT_SUCCESS;
}