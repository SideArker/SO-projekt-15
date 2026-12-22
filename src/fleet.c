#include "fleet.h"

#include <stdio.h>
#include <stdlib.h>

// init całej floty, losowo rozmieszcza pojazdy w punktach
void fleet_init(Fleet *fleet, unsigned int seed)
{

    //  limity
    int remaining[VEHICLE_CLASS_COUNT] =
    {
        CLASS_A_LIMIT,
        CLASS_B_LIMIT,
        CLASS_C_LIMIT,
        CLASS_D_LIMIT,
        CLASS_SUV_LIMIT,
        CLASS_VAN_LIMIT
    };

    srand(seed);

    for (int branch = 0; branch < BRANCH_COUNT; branch++)
    {
        for (int class_id = 0; class_id < VEHICLE_CLASS_COUNT; class_id++)
        {
            int max = MAX_CARS_PER_CLASS_PER_BRANCH;

            // limit klasy
            if (remaining[class_id] < max)
            {
                max = remaining[class_id];
            }

            int count = rand() % (max + 1);

            fleet->counts[branch][class_id] = count;
            remaining[class_id] -= count;
        }
    }
}


// wypisanie floty 
void fleet_print(const Fleet *fleet)
{
    const char *class_names[VEHICLE_CLASS_COUNT] = { "A", "B", "C", "D", "SUV", "VAN" };
    int totals[VEHICLE_CLASS_COUNT] = { 0 };

    printf("\nStan początkowy floty:\n");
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
            int count = fleet->counts[branch][class_id];

            printf("%5d", count);
            totals[class_id] += count;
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