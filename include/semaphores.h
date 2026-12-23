#ifndef SEMAPHORES_H
#define SEMAPHORES_H

int ipc_create_semaphore(void);
int ipc_lock_semaphore(int sem_id);
int ipc_unlock_semaphore(int sem_id);
int ipc_remove_semaphore(int sem_id);

#endif