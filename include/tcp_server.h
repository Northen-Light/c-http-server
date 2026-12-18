#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <unistd.h>
#include <stdint.h>

#define KB                                          1024
#define MAX_REQUEST_BUFFER_SIZE                     4 * KB
#define CHUNK_BUFFER_SIZE                           4 * KB

typedef ssize_t (*tcp_server_receive_callback_t)(int client_fd, char *buffer, size_t length);

int tcp_server_init(uint16_t port);
void tcp_server_set_receive_callback(tcp_server_receive_callback_t cb);
ssize_t tcp_server_send(int client_fd, const char *buffer, size_t length);

#endif