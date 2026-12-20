#ifndef CONFIG_H
#define CONFIG_H

#define BRANCH_COUNT 5
#define FIXED_PROCESS_COUNT (1 + 3 + BRANCH_COUNT)

// Domyślne parametry uruchomienia
#define DEFAULT_CLIENTS 100
#define DEFAULT_MAX_ACTIVE 20
#define DEFAULT_SEED 42
#define DEFAULT_TIME_SCALE_MS 1000

// Ograniczenia konfiguracji
#define MAX_CLIENTS 100000
#define MAX_ACTIVE_CLIENTS 256
#define MAX_TIME_SCALE_MS 60000

typedef struct {
    int clients;
    int max_active;
    unsigned int seed;
    int time_scale_ms;
} Config;

typedef enum {
    CONFIG_OK,
    CONFIG_HELP,
    CONFIG_ERROR
} ConfigResult;

ConfigResult config_parse(Config *config, int argc, char *argv[]);
void config_print_usage(const char *program);
void config_print(const Config *config);

#endif