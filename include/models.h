#ifndef MODELS_H
#define MODELS_H

#include "config.h"

typedef enum
{
    CLASS_A,
    CLASS_B,
    CLASS_C,
    CLASS_D,
    CLASS_SUV,
    CLASS_VAN
} VehicleClass;

typedef enum
{
    VEHICLE_AVAILABLE,
    VEHICLE_RESERVED,
    VEHICLE_PENDING_PICKUP,
    VEHICLE_RENTED,
    VEHICLE_CLEANING,
    VEHICLE_DAMAGED
} VehicleStatus;

typedef struct
{
    int id;
    VehicleClass class_id;
    int branch; // numer punktu
    int seats;
    VehicleStatus status;
    int owner_client_id; // 0 = brak właściciela
    int rental_id; // 0 = brak aktywnego wynajmu
} Vehicle;

typedef struct
{
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count;
    int next_rental_id; // startuje od 1
} Fleet;

typedef struct
{
    int id;
    int group_size;
    int has_reservation;
    int pickup_branch;
    int return_branch;
    VehicleClass requested_class;
    int duration_hours;
    int accepts_redirect;
    int age;
    int license_months;
    int has_id;
    int has_card;
    int wants_insurance;
    int exceeds_km_limit;
    int has_extra_driver;
    int incomplete_tank;
} ClientProfile;

typedef struct
{
    int sem_id;
    int log_sem_id;
    int queue_id;
    Fleet fleet;
} SharedState;

#endif