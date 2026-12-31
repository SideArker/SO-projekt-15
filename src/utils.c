#include "utils.h"
#include "errors.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int parse_argument(const char *argument)
{
    char *end;

    errno = 0;
    long value = strtol(argument, &end, 10);

    if (errno != 0 || end == argument || *end != '\0' || value < 0 || value > INT_MAX)
    {
        char msg[128];
        snprintf(msg, sizeof(msg), "Nieprawidłowy argument: %s.", argument);
        report_error(msg);
        return -1;
    }

    return (int)value;
}

int random_range(int min, int max)
{
    return min + (rand() % (max - min + 1));
}

int random_chance(int percent)
{
    return random_range(1, 100) <= percent;
}

void sleep_ms(int ms)
{
    struct timespec req;
    req.tv_sec = ms / 1000;
    req.tv_nsec = (long)(ms % 1000) * 1000000L;

    while (nanosleep(&req, &req) == -1 && errno == EINTR)
    {
        continue;
    }
}