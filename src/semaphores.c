#include "semaphores.h"
#include "config.h"
#include "errors.h"

#include <errno.h>
#include <sys/ipc.h>
#include <sys/sem.h>

// definicja semun jeżeli jej nie ma w bibliotece systemowej
#ifdef _SEM_SEMUN_UNDEFINED
union semun
{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};
#endif

int ipc_create_semaphore(void)
{
    int sem_id = semget(IPC_PRIVATE, 1, IPC_CREAT | IPC_PERMISSIONS);

    if (sem_id == -1)
    {
        report_sys_error("Nie udało się utworzyć semafora (semget)");
        return -1;
    }

    // początkowa wartość semafora
    union semun value;
    value.val = 1;

    if (semctl(sem_id, 0, SETVAL, value) == -1)
    {
        report_sys_error("Nie udało się ustawić wartości semafora (semctl)");
        ipc_remove_semaphore(sem_id);
        return -1;
    }

    return sem_id;
}

// zmiana wartości semafora
static int ipc_semaphore_change(int sem_id, short change)
{
    struct sembuf operation;

    operation.sem_num = 0;
    operation.sem_op = change;
    operation.sem_flg = SEM_UNDO;

    while (semop(sem_id, &operation, 1) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        report_sys_error("Nie udało się wykonać operacji na semaforze (semop)");
        return -1;
    }

    return 0;
}

int ipc_lock_semaphore(int sem_id)
{
    return ipc_semaphore_change(sem_id, -1);
}

int ipc_unlock_semaphore(int sem_id)
{
    return ipc_semaphore_change(sem_id, 1);
}

int ipc_remove_semaphore(int sem_id)
{
    if (semctl(sem_id, 0, IPC_RMID) == -1)
    {
        report_sys_error("Nie udało się usunąć semafora (semctl)");
        return -1;
    }

    return 0;
}