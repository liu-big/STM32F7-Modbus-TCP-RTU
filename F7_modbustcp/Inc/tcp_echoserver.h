#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#define     MAX_NAME_SIZE       32

struct name
{
        int     length;
        char    bytes[MAX_NAME_SIZE];
};

void Tcp_Server_Init(void);

#endif
