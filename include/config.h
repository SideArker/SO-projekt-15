#ifndef CONFIG_H
#define CONFIG_H

// te define'y już się robią confusing

// IPC i logowanie
#define IPC_PERMISSIONS 0600 // prawa dostępu do shm, semaforów i kolejki
#define LOG_DIR_PATH "logs"
#define LOG_FILE_PATH "logs/simulation.log"
#define LOG_PERMISSIONS 0600

// Procesy i punkty wypożyczalni
#define BRANCH_COUNT 5 // liczba punktów (W1-W5, W5 to lotnisko)
#define FIXED_PROCESS_COUNT (4 + BRANCH_COUNT) // main, manager, reservation, cashier + workery

#define MANAGER_PATH "./bin/manager"
#define RESERVATION_PATH "./bin/reservation"
#define CASHIER_PATH "./bin/cashier"
#define WORKER_PATH "./bin/worker"
#define CLIENT_PATH "./bin/client"

// Parametry uruchomienia (CLI): wartości domyślne i limity
#define DEFAULT_CLIENTS 100 // domyślna łączna liczba klientów
#define MAX_CLIENTS 100000 // górny limit --clients
#define DEFAULT_MAX_ACTIVE_CLIENTS 20 // domyślny limit aktywnych klientów naraz
#define MAX_ACTIVE_CLIENTS 256 // górny limit --max-active
#define DEFAULT_SEED 42 // domyślne ziarno generatora losowego
#define DEFAULT_TIME_SCALE_MS 1000 // ms rzeczywiste na 1 h symulacji
#define MAX_TIME_SCALE_MS 60000 // górny limit --time-scale

// Flota pojazdów (limity aut)
#define VEHICLE_CLASS_COUNT 6 // A, B, C, D, SUV, VAN
#define MAX_CARS_PER_CLASS_PER_BRANCH 5 // max aut jednej klasy w punkcie przy starcie

#define CLASS_A_LIMIT 15 // globalny limit klasy A (mini, 4 miejsca)
#define CLASS_B_LIMIT 15 // globalny limit klasy B (miejskie, 4-5 miejsc)
#define CLASS_C_LIMIT 10 // globalny limit klasy C (kompakt, 5 miejsc)
#define CLASS_D_LIMIT 10 // globalny limit klasy D (premium, 5 miejsc)
#define CLASS_SUV_LIMIT 8 // globalny limit klasy SUV (5 miejsc)
#define CLASS_VAN_LIMIT 4 // globalny limit klasy VAN (do 9 miejsc)
#define MAX_VEHICLES (CLASS_A_LIMIT + CLASS_B_LIMIT + CLASS_C_LIMIT + CLASS_D_LIMIT + CLASS_SUV_LIMIT + CLASS_VAN_LIMIT)

// Klienci i wymagania kierowcy
#define CLIENT_SPAWN_MIN_MS 10 // min. odstęp między pojawieniem się klientów [ms]
#define CLIENT_SPAWN_MAX_MS 100 // max. odstęp między pojawieniem się klientów [ms]
#define MAX_GROUP_SIZE 9 // max liczba osób w grupie klienta
#define MAX_RENTAL_HOURS_RESERVED 23 // max czas wynajmu z rezerwacją [h]
#define MAX_RENTAL_HOURS_WALKIN 24 // max czas wynajmu bez rezerwacji [h]
#define MIN_DRIVER_AGE 21 // min. wiek kierowcy [lata]
#define MIN_PREMIUM_DRIVER_AGE 25 // min. wiek dla klasy D [lata]
#define MIN_LICENSE_MONTHS 12 // min. staż prawa jazdy [miesiące]

// Prawdopodobieństwa zachowań klienta [%]
#define CLIENT_RESERVATION_PERCENT 80 // wcześniejsza rezerwacja
#define CLIENT_REDIRECT_ACCEPT_PERCENT 50 // zgoda na przekierowanie do innego punktu
#define CLIENT_INELIGIBLE_PERCENT 2 // brak spełnionych wymogów kierowcy
#define CLIENT_INSURANCE_PERCENT 2 // dokupienie pełnego ubezpieczenia
#define CLIENT_EXTRA_KM_PERCENT 10 // przekroczenie limitu kilometrów
#define CLIENT_EXTRA_DRIVER_PERCENT 1 // dodatkowy kierowca
#define CLIENT_INCOMPLETE_TANK_PERCENT 5 // zwrot z niepełnym bakiem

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