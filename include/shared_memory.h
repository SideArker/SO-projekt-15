#ifndef IPC_H
#define IPC_H

#include "models.h"

int ipc_create_shared_memory(void);
SharedState *ipc_attach_shared_memory(int shm_id);
int ipc_detach_shared_memory(SharedState *state);
int ipc_remove_shared_memory(int shm_id);

#endif