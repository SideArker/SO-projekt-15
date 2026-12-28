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
    VEHICLE_AVAILABLE
} VehicleStatus;

typedef struct
{
    int id;
    VehicleClass class_id;
    int branch; // numer punktu
    int seats;
    VehicleStatus status;
} Vehicle;

typedef struct
{
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count;
} Fleet;

typedef struct
{
    Fleet fleet;
} SharedState;

#endif