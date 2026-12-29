#include "errors.h"

#include <errno.h>
#include <stdio.h>

void report_error(const char *message)
{
    fprintf(stderr, "Błąd: %s\n", message);
}

void report_sys_error(const char *context)
{
    // zapisujemy do zmiennej bo perror lub fprintf moze je zastąpić
    int err = errno;
    perror(context);
    fprintf(stderr, "Kod errno: %d\n", err);
    errno = err;
}