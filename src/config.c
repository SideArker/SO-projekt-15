#include "config.h"
#include "errors.h"

#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include "utils.h"

void config_print_usage(const char *program)
{
    printf("Użycie: %s [opcje]\n", program);

    printf("\t%-16s %s\n", "--clients N", "Liczba klientów");
    printf("\t%-16s %s\n", "--max-active N", "Limit aktywnych klientów");
    printf("\t%-16s %s\n", "--seed N", "Ziarno losowania");
    printf("\t%-16s %s\n", "--time-scale N", "Milisekundy na godzinę symulacji");
    printf("\t%-16s %s\n", "--help", "Wyświetl pomoc");
}

ConfigResult config_parse(Config *config, int argc, char *argv[])
{
    *config = (Config)
    {
        .clients = DEFAULT_CLIENTS,
        .max_active = DEFAULT_MAX_ACTIVE_CLIENTS,
        .seed = DEFAULT_SEED,
        .time_scale_ms = DEFAULT_TIME_SCALE_MS
    };

    for (int i = 1; i < argc; i++)
    {
        const char *option = argv[i];

        if (strcmp(option, "--help") == 0)
        {
            return CONFIG_HELP;
        }

        if (i + 1 >= argc)
        {
            char msg[128];
            snprintf(msg, sizeof(msg), "Brak wartości argumentu %s.", option);
            report_error(msg);
            return CONFIG_ERROR;
        }

        const char *argument = argv[++i];
        int value = parse_argument(argument);

        if (value == -1)
        {
            return CONFIG_ERROR;
        }

        if (strcmp(option, "--clients") == 0 && value >= 1 && value <= MAX_CLIENTS)
        {
            config->clients = (int)value;
        }
        else if (strcmp(option, "--max-active") == 0 && value >= 1 && value <= MAX_ACTIVE_CLIENTS)
        {
            config->max_active = (int)value;
        }
        else if (strcmp(option, "--seed") == 0)
        {
            config->seed = (unsigned int)value;
        }
        else if (strcmp(option, "--time-scale") == 0 && value >= 1 && value <= MAX_TIME_SCALE_MS)
        {
            config->time_scale_ms = (int)value;
        }
        else
        {
            char msg[128];
            snprintf(msg, sizeof(msg), "Nieprawidłowy argument lub wartość: %s %s.", option, argument);
            report_error(msg);
            return CONFIG_ERROR;
        }
    }

    if (config->max_active > config->clients)
    {
        config->max_active = config->clients;
    }

    struct rlimit limit;

    if (getrlimit(RLIMIT_NPROC, &limit) == -1)
    {
        report_sys_error("Nie można odczytać limitu procesów");
        return CONFIG_ERROR;
    }

    rlim_t required = (rlim_t)(FIXED_PROCESS_COUNT + config->max_active);

    if (limit.rlim_cur != RLIM_INFINITY && required > limit.rlim_cur)
    {
        report_error("Liczba procesów przekracza limit systemowy.");
        return CONFIG_ERROR;
    }

    return CONFIG_OK;
}

void config_print(const Config *config)
{
    puts("Konfiguracja symulacji:");

    printf("\tLiczba klientów: %d\n", config->clients);
    printf("\tMaksymalnie aktywnych: %d\n", config->max_active);
    printf("\tZiarno losowania: %u\n", config->seed);
    printf("\tCzas: %d ms rzeczywistych = 1 godzina symulacji\n", config->time_scale_ms);
}