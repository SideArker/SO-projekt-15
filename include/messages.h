#ifndef MESSAGES_H
#define MESSAGES_H


#include <sys/types.h>

typedef enum
{
    MESSAGE_PING
} MessageType;

typedef struct
{
    long mtype;
    MessageType type;
    pid_t sender_pid;
} Message;

#endif