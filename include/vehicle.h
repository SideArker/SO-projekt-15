#ifndef MODEL_H
#define MODEL_H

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

typedef struct
{
    // TODO: zmienić na structy pojazdów
    int counts[BRANCH_COUNT][VEHICLE_CLASS_COUNT];
} Fleet;

typedef struct
{
    Fleet fleet;
} SharedState;

#endif