#ifndef FLEET_H
#define FLEET_H

#include "vehicle.h"

void fleet_init(Fleet *fleet, unsigned int seed);
void fleet_print(const Fleet *fleet);

#endif