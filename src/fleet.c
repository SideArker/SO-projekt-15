#include "fleet.h"

#include <stdio.h>
#include <stdlib.h>

static int seats_for_class(VehicleClass class_id)
{
    switch (class_id)
    {
        case CLASS_A:
            return 4;
        case CLASS_B:
            return 4 + (rand() % 2);
        case CLASS_C:
        case CLASS_D:
        case CLASS_SUV:
            return 5;
        case CLASS_VAN:
            return 9;
        default:
            return 0;
    }
}

void fleet_init(Fleet *fleet, unsigned int seed)
{
    int limits[VEHICLE_CLASS_COUNT] =
    {
        CLASS_A_LIMIT,
        CLASS_B_LIMIT,
        CLASS_C_LIMIT,
        CLASS_D_LIMIT,
        CLASS_SUV_LIMIT,
        CLASS_VAN_LIMIT
    };

    fleet->vehicle_count = 0;
    fleet->next_rental_id = 1;
    srand(seed);

    int next_id = 1;

    for (int class_id = 0; class_id < VEHICLE_CLASS_COUNT; class_id++)
    {
        int remaining = limits[class_id];
        // Startujemy od losowego punktu, żeby W1 nie zgarniało zawsze najwięcej aut
        int start_branch = rand() % BRANCH_COUNT;

        for (int offset = 0; offset < BRANCH_COUNT; offset++)
        {
            int branch = ((start_branch + offset) % BRANCH_COUNT) + 1;
            int max = MAX_CARS_PER_CLASS_PER_BRANCH;

            if (remaining < max)
            {
                max = remaining;
            }

            int count = rand() % (max + 1);

            for (int i = 0; i < count; i++)
            {
                Vehicle *vehicle = &fleet->vehicles[fleet->vehicle_count];

                vehicle->id = next_id++;
                vehicle->class_id = (VehicleClass)class_id;
                vehicle->branch = branch;
                vehicle->seats = seats_for_class((VehicleClass)class_id);
                vehicle->status = VEHICLE_AVAILABLE;
                vehicle->owner_client_id = 0;
                vehicle->rental_id = 0;

                fleet->vehicle_count++;
            }

            remaining -= count;
        }
    }
}

void fleet_print(const Fleet *fleet)
{
    const char *class_names[VEHICLE_CLASS_COUNT] = { "A", "B", "C", "D", "SUV", "VAN" };
    int counts[BRANCH_COUNT][VEHICLE_CLASS_COUNT] = { 0 };
    int totals[VEHICLE_CLASS_COUNT] = { 0 };

    for (int i = 0; i < fleet->vehicle_count; i++)
    {
        const Vehicle *vehicle = &fleet->vehicles[i];
        counts[vehicle->branch - 1][vehicle->class_id]++;
        totals[vehicle->class_id]++;
    }

    printf("\nStan początkowy floty (łącznie: %d):\n", fleet->vehicle_count);
    printf("%-8s", "Punkt");

    for (int class_id = 0; class_id < VEHICLE_CLASS_COUNT; class_id++)
    {
        printf("%5s", class_names[class_id]);
    }

    printf("\n");

    for (int branch = 0; branch < BRANCH_COUNT; branch++)
    {
        printf("W%-7d", branch + 1);

        for (int class_id = 0; class_id < VEHICLE_CLASS_COUNT; class_id++)
        {
            printf("%5d", counts[branch][class_id]);
        }

        printf("\n");
    }

    printf("%-8s", "Razem");

    for (int class_id = 0; class_id < VEHICLE_CLASS_COUNT; class_id++)
    {
        printf("%5d", totals[class_id]);
    }

    printf("\n");
}

static Vehicle *find_vehicle_by_id(Fleet *fleet, int vehicle_id)
{
    for (int i = 0; i < fleet->vehicle_count; i++)
    {
        if (fleet->vehicles[i].id == vehicle_id)
        {
            return &fleet->vehicles[i];
        }
    }

    return NULL;
}

static Vehicle *find_available_in_class(Fleet *fleet, int branch, VehicleClass class_id, int min_seats)
{
    for (int i = 0; i < fleet->vehicle_count; i++)
    {
        Vehicle *vehicle = &fleet->vehicles[i];

        if (vehicle->branch == branch &&
            vehicle->status == VEHICLE_AVAILABLE &&
            vehicle->class_id == class_id &&
            vehicle->seats >= min_seats)
        {
            return vehicle;
        }
    }

    return NULL;
}

int fleet_hold_available(Fleet *fleet, int branch, VehicleClass requested_class, int min_seats, int allow_upgrade, int client_id)
{
    if (client_id <= 0 || branch < 1 || branch > BRANCH_COUNT || min_seats < 1)
    {
        return -1;
    }

    Vehicle *vehicle = find_available_in_class(fleet, branch, requested_class, min_seats);

    // Najpierw klasa którą chce klient, potem najmniejsza wyższa klasa bez dopłaty
    if (vehicle == NULL && allow_upgrade)
    {
        for (int class_id = requested_class + 1; class_id < VEHICLE_CLASS_COUNT; class_id++)
        {
            vehicle = find_available_in_class(fleet, branch, (VehicleClass)class_id, min_seats);

            if (vehicle != NULL)
            {
                break;
            }
        }
    }

    if (vehicle == NULL)
    {
        return -1;
    }

    vehicle->status = VEHICLE_PENDING_PICKUP;
    vehicle->owner_client_id = client_id;
    vehicle->rental_id = fleet->next_rental_id++;

    return vehicle->id;
}

int fleet_confirm_pickup(Fleet *fleet, int vehicle_id, int client_id)
{
    Vehicle *vehicle = find_vehicle_by_id(fleet, vehicle_id);

    if (vehicle == NULL ||
        client_id <= 0 ||
        vehicle->owner_client_id != client_id ||
        vehicle->status != VEHICLE_PENDING_PICKUP)
    {
        return -1;
    }

    vehicle->status = VEHICLE_RENTED;
    return 0;
}

int fleet_release_vehicle(Fleet *fleet, int vehicle_id, int client_id)
{
    Vehicle *vehicle = find_vehicle_by_id(fleet, vehicle_id);

    if (vehicle == NULL ||
        client_id <= 0 ||
        vehicle->owner_client_id != client_id ||
        (vehicle->status != VEHICLE_PENDING_PICKUP && vehicle->status != VEHICLE_RESERVED))
    {
        return -1;
    }

    vehicle->status = VEHICLE_AVAILABLE;
    vehicle->owner_client_id = 0;
    vehicle->rental_id = 0;
    return 0;
}