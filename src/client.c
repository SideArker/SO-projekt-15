#include "shared_memory.h"
#include "logger.h"
#include "utils.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>

static VehicleClass pick_class_for_group(int group_size)
{
    if (group_size <= 4)
    {
        return (VehicleClass)random_range(CLASS_A, CLASS_VAN);
    }

    // Klasa A ma tylko 4 miejsca; B może mieć 4 lub 5 (sprawdzane przy przydziale)
    if (group_size == 5)
    {
        return (VehicleClass)random_range(CLASS_B, CLASS_VAN);
    }

    return CLASS_VAN;
}

static void init_client_profile(ClientProfile *profile, int client_id)
{
    profile->id = client_id;
    profile->group_size = random_range(1, MAX_GROUP_SIZE);
    profile->has_reservation = random_chance(CLIENT_RESERVATION_PERCENT);
    profile->pickup_branch = random_range(1, BRANCH_COUNT);
    profile->return_branch = random_range(1, BRANCH_COUNT);
    profile->requested_class = pick_class_for_group(profile->group_size);

    int max_hours = profile->has_reservation ? MAX_RENTAL_HOURS_RESERVED : MAX_RENTAL_HOURS_WALKIN;
    profile->duration_hours = random_range(1, max_hours);
    profile->accepts_redirect = random_chance(CLIENT_REDIRECT_ACCEPT_PERCENT);

    int min_age = (profile->requested_class == CLASS_D) ? MIN_PREMIUM_DRIVER_AGE : MIN_DRIVER_AGE;
    profile->age = random_range(min_age, 70);
    profile->license_months = random_range(MIN_LICENSE_MONTHS, (profile->age - 18) * 12);
    profile->has_id = 1;
    profile->has_card = 1;

    if (random_chance(CLIENT_INELIGIBLE_PERCENT))
    {
        int reason = random_range(0, 3);

        if (reason == 0)
        {
            profile->age = random_range(18, min_age - 1);

            if (profile->license_months > (profile->age - 18) * 12)
            {
                profile->license_months = (profile->age - 18) * 12;
            }
        }
        else if (reason == 1)
        {
            profile->license_months = random_range(0, MIN_LICENSE_MONTHS - 1);
        }
        else if (reason == 2)
        {
            profile->has_id = 0;
        }
        else
        {
            profile->has_card = 0;
        }
    }

    profile->wants_insurance = random_chance(CLIENT_INSURANCE_PERCENT);
    profile->exceeds_km_limit = random_chance(CLIENT_EXTRA_KM_PERCENT);
    profile->has_extra_driver = random_chance(CLIENT_EXTRA_DRIVER_PERCENT);
    profile->incomplete_tank = random_chance(CLIENT_INCOMPLETE_TANK_PERCENT);
}

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        report_error("Nieprawidłowe argumenty klienta.");
        return EXIT_FAILURE;
    }

    int shm_id = parse_argument(argv[1]);
    int client_id = parse_argument(argv[2]);
    int seed = parse_argument(argv[3]);

    if (shm_id < 0 || client_id < 1 || seed < 0)
    {
        return EXIT_FAILURE;
    }

    SharedState *state = ipc_attach_shared_memory(shm_id);

    if (state == NULL)
    {
        return EXIT_FAILURE;
    }

    int log_sem_id = state->log_sem_id;

    if (ipc_detach_shared_memory(state) == -1)
    {
        return EXIT_FAILURE;
    }

    srand((unsigned int)seed);

    ClientProfile profile;
    init_client_profile(&profile, client_id);

    const char *class_names[VEHICLE_CLASS_COUNT] = { "A", "B", "C", "D", "SUV", "VAN" };
    char message[256];

    snprintf(
        message,
        sizeof(message),
        "id=%d group=%d res=%d pickup=W%d return=W%d class=%s hours=%d "
        "redirect=%d age=%d lic=%d doc=%d card=%d "
        "ins=%d km=%d extra=%d tank=%d",
        profile.id, profile.group_size, profile.has_reservation,
        profile.pickup_branch, profile.return_branch,
        class_names[profile.requested_class], profile.duration_hours,
        profile.accepts_redirect, profile.age, profile.license_months,
        profile.has_id, profile.has_card,
        profile.wants_insurance, profile.exceeds_km_limit,
        profile.has_extra_driver, profile.incomplete_tank
    );

    if (logger_log(log_sem_id, "CLIENT", "START", message) == -1)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}