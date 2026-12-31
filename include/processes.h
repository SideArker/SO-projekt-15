#ifndef PROCESSES_H
#define PROCESSES_H

#include "config.h"

int start_processes(int shm_id, int log_sem_id, int queue_id, const Config *config);

#endif