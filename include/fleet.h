#ifndef FLEET_H
#define FLEET_H

#include "models.h"

void fleet_init(Fleet *fleet, unsigned int seed);
void fleet_print(const Fleet *fleet);

// Wywoływać tylko pod sem_id
int fleet_hold_available(Fleet *fleet, int branch, VehicleClass requested_class, int min_seats, int allow_upgrade, int client_id);
int fleet_confirm_pickup(Fleet *fleet, int vehicle_id, int client_id);
int fleet_release_vehicle(Fleet *fleet, int vehicle_id, int client_id);

#endif