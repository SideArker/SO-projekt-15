#include "logger.h"
#include "utils.h"
#include "errors.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 5)
    {
        report_error("Nieprawidłowe argumenty procesu rezerwacji.");
        return EXIT_FAILURE;
    }

    int shm_id = parse_argument(argv[1]);
    int sem_id = parse_argument(argv[2]);
    int queue_id = parse_argument(argv[3]);
    int log_sem_id = parse_argument(argv[4]);

    if (shm_id < 0 || sem_id < 0 || queue_id < 0 || log_sem_id < 0)
    {
        return EXIT_FAILURE;
    }

    char message[128];
    snprintf(message, sizeof(message), "shm_id=%d sem_id=%d queue_id=%d", shm_id, sem_id, queue_id);

    if (logger_log(log_sem_id, "RESERVATION", "START", message) == -1)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}