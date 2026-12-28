#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H
#include "messages.h"

int ipc_create_message_queue(void);
int ipc_send_message(int queue_id, const Message *message);
int ipc_receive_message(int queue_id, Message *message, long mtype, int flags);
int ipc_remove_message_queue(int queue_id);

#endif