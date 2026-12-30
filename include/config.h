#ifndef CONFIG_H
#define CONFIG_H

// Uprawnienia do IPC
#define IPC_PERMISSIONS 0600

// Logowanie
#define LOG_DIR_PATH "logs"
#define LOG_FILE_PATH "logs/simulation.log"
#define LOG_PERMISSIONS 0600

// Procesy
#define BRANCH_COUNT 5 // liczba punktów wypożyczalni
#define FIXED_PROCESS_COUNT (4 + BRANCH_COUNT) // 4 główne (main, manager, reservation, cashier) + workery

// Domyślne parametry uruchomienia
#define DEFAULT_CLIENTS 100
#define DEFAULT_MAX_ACTIVE_CLIENTS 20
#define DEFAULT_SEED 42
#define DEFAULT_TIME_SCALE_MS 1000

// Ścieżki programów
#define MANAGER_PATH "./bin/manager"
#define RESERVATION_PATH "./bin/reservation"
#define CASHIER_PATH "./bin/cashier"
#define WORKER_PATH "./bin/worker"
#define CLIENT_PATH "./bin/client"

// Ograniczenia konfiguracji
#define MAX_CLIENTS 100000
#define MAX_ACTIVE_CLIENTS 256
#define MAX_TIME_SCALE_MS 60000

// Flota pojazdów
#define VEHICLE_CLASS_COUNT 6 // Ilość klas pojazdów
#define MAX_CARS_PER_CLASS_PER_BRANCH 5 // Max pojazdów danym punktcie per klasa

#define CLASS_A_LIMIT 15
#define CLASS_B_LIMIT 15
#define CLASS_C_LIMIT 10
#define CLASS_D_LIMIT 10
#define CLASS_SUV_LIMIT 8
#define CLASS_VAN_LIMIT 4
#define MAX_VEHICLES (CLASS_A_LIMIT + CLASS_B_LIMIT + CLASS_C_LIMIT + CLASS_D_LIMIT + CLASS_SUV_LIMIT + CLASS_VAN_LIMIT)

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