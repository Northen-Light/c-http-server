#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#include "http_server.h"
#include "strk_map.h"

#define KB                                          1024
#define MAX_REQUEST_BUFFER_SIZE                     4 * KB
#define CHUNK_BUFFER_SIZE                           4 * KB

static char buffer[MAX_REQUEST_BUFFER_SIZE];
static strk_map_node_t *path_to_handler_map = NULL;

static ssize_t on_receive_callback(int client_fd, char *buffer, size_t length);
static int tcp_server_init(uint16_t port);
static ssize_t tcp_server_send(int client_fd, const char *buffer, size_t length);
static ssize_t tcp_server_receive(int client_fd);

int http_server_init(uint16_t port) {
  return tcp_server_init(port);
}

void http_server_get(const char *path, http_server_get_callback_t cb) {
  if (path_to_handler_map == NULL) path_to_handler_map = strk_map_create();
  strk_map_insert(path_to_handler_map, path, cb);
}

static ssize_t on_receive_callback(int client_fd, char *buffer, size_t length) {
  #ifdef DEBUG
    printf("\nServer received %zd bytes\n\n", length);
  #endif

  request_t *request = (request_t *)malloc(sizeof(request_t));

  uint16_t b_offset_prev = 0;
  uint16_t b_offset = 0;
  uint8_t token_count = 0; 
  size_t len = 0;

  /**
   * 1. Parse request line
   */

  while (!(buffer[b_offset] == '\r' && buffer[b_offset + 1] == '\n')) {
    if (buffer[b_offset] == ' ') {
      len = b_offset - b_offset_prev;

      switch (token_count) {
        case 0: {
          char *method = alloca(len);
          strncpy(method, buffer + b_offset_prev, len);
          method[len] = '\0';

          if (strcmp(method, "GET") == 0) request -> method = GET;
          else if (strcmp(method, "POST") == 0) request -> method = POST;
          request -> body = NULL;
          break;
        }

        case 1: {
          char *pathname = alloca(len);
          strncpy(pathname, buffer + b_offset_prev, len);
          pathname[len] = '\0';

          request -> pathname = pathname;
          break;
        }

        default: {
          break;
        }
      }

      token_count++;
      b_offset++;
      b_offset_prev = b_offset;
      continue;
    }

    b_offset++;
  }

  len = b_offset - b_offset_prev;

  char *protocol = alloca(len);
  strncpy(protocol, buffer + b_offset_prev, len);
  protocol[len] = '\0';

  request -> protocol = protocol;

  b_offset += 2;
  b_offset_prev = b_offset;

  /**
   * 2. Parse request headers
   */

  strk_map_node_t *headers_map = strk_map_create();
  request -> headers_map = headers_map;

  while (1) {
    
    char *key, *value;
    size_t len = 0;
    bool first_split_done = false;

    while (!(buffer[b_offset] == '\r' && buffer[b_offset + 1] == '\n')) {
      if (!first_split_done && buffer[b_offset] == ':') {
        len = b_offset - b_offset_prev;

        key = alloca(len);
        strncpy(key, buffer + b_offset_prev, len);
        key[len] = '\0';
        
        b_offset += 2;
        b_offset_prev = b_offset;
        first_split_done = true;
        continue;
      }

      b_offset++;
    }

    len = b_offset - b_offset_prev;
    
    value = alloca(len);
    strncpy(value, buffer + b_offset_prev, len);
    value[len] = '\0';

    strk_map_insert(headers_map, key, value); 

    if ((buffer[b_offset] == '\r' && buffer[b_offset + 1] == '\n' && 
        buffer[b_offset + 2] == '\r' && buffer[b_offset + 3] == '\n')) {
      b_offset += 4;
      b_offset_prev = b_offset;
      break;
    }

    b_offset += 2;
    b_offset_prev = b_offset;
  } 

  /**
   * 3. Call handler for that path
   */

  http_server_get_callback_t cb = strk_map_find(path_to_handler_map, request -> pathname);
  
  if (!cb) {
    cb = strk_map_find(path_to_handler_map, "/not-found");
  }

  const char *response = cb(request);

  /**
   * 4. Send response
   */
  ssize_t status = tcp_server_send(client_fd, response, strlen(response));
  // free((void *)response);

  printf("Server sent %lu bytes\n", strlen(response));
  printf("==========================================================================\n");
  return status;
}

static int tcp_server_init(uint16_t port) {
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

  #ifdef DEBUG
    printf("\nDEBUG: Listening on port %d, waiting for connections...\n\n", port);
  #endif

  while (1) {
    int client_fd = accept(server_fd, NULL, NULL);
     #ifdef DEBUG
      time_t now = time(NULL);
      printf("DEBUG: Accepted with client %d at %s\n", client_fd, ctime(&now));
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
  
  return status;
}

static ssize_t tcp_server_receive(int client_fd) {
  ssize_t n;
  ssize_t status;
  size_t offset = 0;

  #ifdef DEBUG
    printf("DEBUG: Server waiting for recv() from client %d ...\n\n", client_fd);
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
  
  status = on_receive_callback(client_fd, buffer, offset);

  return status;
}

static ssize_t tcp_server_send(int client_fd, const char *buffer, size_t length) {
  ssize_t bytes = send(client_fd, buffer, length, 0);
  
  #ifdef DEBUG
    printf("Send %zd bytes\n", bytes);
  #endif

  return bytes;
}