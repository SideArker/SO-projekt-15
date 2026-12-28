#ifndef LOGGER_H
#define LOGGER_H

// Przygotowuje katalog do logów i czyści też logi
int logger_init(void);

// Zapisuje wiersz logu do pliko oraz stdout
int logger_log(int log_sem_id, const char *role, const char *event, const char *message);

#endif