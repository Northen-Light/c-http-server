#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <unistd.h>
#include <stdint.h>

#define MAX_REQUEST_BUFFER_SIZE                     1024
#define CHUNK_BUFFER_SIZE                             64

typedef int (*tcp_server_receive_callback_t)(int client_fd, char *buffer, size_t length);

int tcp_server_init(uint16_t port);
void tcp_server_set_receive_callback(tcp_server_receive_callback_t cb);
int tcp_server_send(int client_fd, const char *buffer, size_t length);

#endif