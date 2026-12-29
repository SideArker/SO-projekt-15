#include "message_queue.h"
#include "config.h"
#include "errors.h"
#include <errno.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>

// Rozmiar danych bez mtype
#define MESSAGE_SIZE (sizeof(Message) - sizeof(long))

int ipc_create_message_queue(void)
{
    int queue_id = msgget(IPC_PRIVATE, IPC_CREAT | IPC_PERMISSIONS);

    if (queue_id == -1)
    {
        report_sys_error("Nie udało się utworzyć kolejki komunikatów (msgget)");
    }

    return queue_id;
}

int ipc_send_message(int queue_id, const Message *message)
{
    while (msgsnd(queue_id, message, MESSAGE_SIZE, 0) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        report_sys_error("Nie udało się wysłać komunikatu (msgsnd)");
        return -1;
    }

    return 0;
}

int ipc_receive_message(int queue_id, Message *message, long mtype, int flags)
{
    while (msgrcv(queue_id, message, MESSAGE_SIZE, mtype, flags) == -1)
    {
        if (errno == EINTR)
        {
            continue;
        }

        report_sys_error("Nie udało się odebrać komunikatu (msgrcv)");
        return -1;
    }

    return 0;
}

int ipc_remove_message_queue(int queue_id)
{
    if (msgctl(queue_id, IPC_RMID, NULL) == -1)
    {
        report_sys_error("Nie udało się usunąć kolejki komunikatów (msgctl)");
        return -1;
    }

    return 0;
}