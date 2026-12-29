#include "utils.h"
#include "errors.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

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