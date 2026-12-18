#include "tcp_server.h"  
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <stdint.h>
#include <netinet/in.h>
#include <time.h>

static char *buffer = NULL;
static tcp_server_receive_callback_t tcp_server_receive_callback = NULL;
static ssize_t tcp_server_receive(int client_fd);

int tcp_server_init(uint16_t port) {
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);  
  if (server_fd == -1) {
    goto exit_path;
  }

  struct sockaddr_in addr = {
    .sin_family = AF_INET,
    .sin_port = htons(port),
    .sin_addr.s_addr = htonl(INADDR_ANY)
  };

  int status = bind(server_fd, (struct sockaddr*) &addr, sizeof(addr));
  if (status == -1) {
    goto exit_path;
  }

  status = listen(server_fd, SOMAXCONN);
  if (status == -1) {
    goto exit_path;
  }
  
  buffer = (char *)malloc(MAX_REQUEST_BUFFER_SIZE);
  if (buffer == NULL) {
    goto exit_path;
  }

  #ifdef DEBUG
    printf("\nDEBUG: Listening on port %d, waiting for connections...\n\n", port);
  #endif

  while (1) {
    int client_fd = accept(server_fd, NULL, NULL);
     #ifdef DEBUG
      time_t now = time(NULL);
      printf("DEBUG: Accepted with client-id %d at %s\n", client_fd, ctime(&now));
    #endif

    if (client_fd == -1) {
      goto exit_path;
    }

    status = tcp_server_receive(client_fd);
    if (status == -1) {
      goto exit_path;
    }

    status = close(client_fd);
    if (status == -1) {
      goto exit_path;
    }
  }

  exit_path:
    close(server_fd);
    free(buffer);
  
  return status;
}

void tcp_server_set_receive_callback(tcp_server_receive_callback_t cb) {
  tcp_server_receive_callback = cb;
}

ssize_t tcp_server_send(int client_fd, const char *buffer, size_t length) {
  ssize_t bytes = send(client_fd, buffer, length, 0);
  
  #ifdef DEBUG
    printf("Send %zd bytes\n", bytes);
  #endif

  return bytes;
}

static ssize_t tcp_server_receive(int client_fd) {
  ssize_t n;
  ssize_t status;
  size_t offset = 0;

  #ifdef DEBUG
    printf("DEBUG: server waiting for recv() from client %d ...\n", client_fd);
  #endif
  
  while ((n = recv(client_fd, buffer + offset, CHUNK_BUFFER_SIZE, 0)) > 0) {
    #ifdef DEBUG
      time_t now = time(NULL);
      printf("DEBUG: Received %zd bytes at %s\n", n, ctime(&now));
      printf("DEBUG: Buffer address = %p\n", (void *)(buffer + offset));
    #endif
    offset += n;

    for (int i = 0; i + 3 < offset; i++) {
      if (buffer[i]     == '\r' &&
          buffer[i + 1] == '\n' &&
          buffer[i + 2] == '\r' && 
          buffer[i + 3] == '\n') {
        goto exit_while;
      } 
    }
  }
  exit_while:

  status = n;
  
  if (status == -1) {
    return -1;
  }
  
  if (tcp_server_receive_callback) {
    status = tcp_server_receive_callback(client_fd, buffer, offset);
  }

  return status;
}

