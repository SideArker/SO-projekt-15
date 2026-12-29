#include "shared_memory.h"
#include "errors.h"

#include <sys/ipc.h>
#include <sys/shm.h>
#include <stdio.h>

// Segment pamięci dla SharedState
int ipc_create_shared_memory(void)
{
    int shm_id = shmget(IPC_PRIVATE, sizeof(SharedState), IPC_CREAT | IPC_PERMISSIONS);

    if (shm_id == -1)
    {
        report_sys_error("Nie udało się utworzyć pamięci dzielonej (shmget)");
    }

    return shm_id;
}

// Podłączenie segmentu do procesu
SharedState *ipc_attach_shared_memory(int shm_id)
{
    void *memory = shmat(shm_id, NULL, 0);

    if (memory == (void *)-1)
    {
        report_sys_error("Nie udało się podłączyć pamięci dzielonej (shmat)");
        return NULL;
    }

    return memory;
}

int ipc_detach_shared_memory(SharedState *state)
{
    if (shmdt(state) == -1)
    {
        report_sys_error("Nie udało się odłączyć pamięci dzielonej (shmdt)");
        return -1;
    }

    return 0;
}

// Usunięcie segmentu pamięci
int ipc_remove_shared_memory(int shm_id)
{
    if (shmctl(shm_id, IPC_RMID, NULL) == -1)
    {
        report_sys_error("Nie udało się usunąć pamięci dzielonej (shmctl)");
        return -1;
    }

    return 0;
}