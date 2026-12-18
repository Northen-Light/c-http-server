#include "http_server.h"
#include "tcp_server.h"
#include "string_key_map.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static string_key_map_node_t *path_to_handler_map = NULL;

static ssize_t on_receive_callback(int client_fd, char *buffer, size_t length);

int http_server_init(uint16_t port) {
  tcp_server_set_receive_callback(on_receive_callback);
  return tcp_server_init(port);
}

void http_server_get(const char *path, http_server_get_callback_t cb) {
  if (path_to_handler_map == NULL) path_to_handler_map = string_key_map_create();
  string_key_map_insert(path_to_handler_map, path, cb);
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

  string_key_map_node_t *headers_map = string_key_map_create();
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

    string_key_map_insert(headers_map, key, value); 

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
  bool free_mem = true;

  http_server_get_callback_t cb = string_key_map_find(path_to_handler_map, request -> pathname);
  
  if (!cb) {
    free_mem = false;  
    cb = string_key_map_find(path_to_handler_map, "/not-found");
  }

  const char *response = cb(request);

  /**
   * 4. Send response
   */
  ssize_t status = tcp_server_send(client_fd, response, strlen(response));
  // if (free_mem) free((void *)response);

  printf("Server sent %lu bytes\n", strlen(response));
  printf("==========================================================================\n");
  return status;
}