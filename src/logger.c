#include "logger.h"
#include "config.h"
#include "semaphores.h"
#include "errors.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

int logger_init(void)
{
    if (mkdir(LOG_DIR_PATH, 0700) == -1 && errno != EEXIST)
    {
        report_sys_error("Nie udało się utworzyć katalogu logów (mkdir)");
        return -1;
    }

    int fd = open(LOG_FILE_PATH, O_WRONLY | O_CREAT | O_TRUNC, LOG_PERMISSIONS);

    if (fd == -1)
    {
        report_sys_error("Nie udało się utworzyć pliku logów (open)");
        return -1;
    }

    if (close(fd) == -1)
    {
        report_sys_error("Nie udało się zamknąć pliku logów (close)");
        return -1;
    }

    return 0;
}

static int write_all_to_file(const char *data, size_t length)
{
    int fd = open(LOG_FILE_PATH, O_WRONLY | O_CREAT | O_APPEND, LOG_PERMISSIONS);

    if (fd == -1)
    {
        report_sys_error("Nie udało się otworzyć pliku logów (open)");
        return -1;
    }

    int status = 0;
    size_t written = 0;

    // Krótkie zapisy oraz przerwanie wywołania
    while (written < length)
    {
        ssize_t result = write(fd, data + written, length - written);

        if (result == -1)
        {
            if (errno == EINTR)
            {
                continue;
            }

            report_sys_error("Nie udało się zapisać do pliku logów (write)");
            status = -1;
            break;
        }

        written += (size_t)result;
    }

    if (close(fd) == -1)
    {
        report_sys_error("Nie udało się zamknąć pliku logów (close)");
        status = -1;
    }

    return status;
}

int logger_log(int log_sem_id, const char *role, const char *event, const char *message)
{
    if (log_sem_id < 0)
    {
        return -1;
    }

    time_t now = time(NULL);
    struct tm time_info;
    char timestamp[32] = "0000-00-00 00:00:00";

    if (localtime_r(&now, &time_info) != NULL)
    {
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &time_info);
    }

    char buffer[512];
    int total_len = snprintf(buffer, sizeof(buffer) - 1, "[%s] [PID:%d] [%s] [%s] %s", timestamp, (int)getpid(), role, event, message);
    
    if (total_len < 0)
    {
        return -1;
    }

    // Ucinamy tekst jak jest za duzy
    if ((size_t)total_len >= sizeof(buffer) - 1)
    {
        total_len = (int)sizeof(buffer) - 2;
    }

    buffer[total_len] = '\n';
    buffer[total_len + 1] = '\0';

    if (ipc_lock_semaphore(log_sem_id) == -1)
    {
        return -1;
    }

    int status = 0;

    if (write_all_to_file(buffer, (size_t)(total_len + 1)) == -1)
    {
        status = -1;
    }

    printf("%s", buffer);
    fflush(stdout);

    if (ipc_unlock_semaphore(log_sem_id) == -1)
    {
        status = -1;
    }

    return status;
}