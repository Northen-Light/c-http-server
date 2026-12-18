#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include <stdint.h>
#include "string_key_map.h"

enum METHOD {
  GET,
  POST
};

typedef struct {
  char *pathname;
  char *protocol;
  string_key_map_node_t *headers_map;
  char *body;
  enum METHOD method;
} request_t;

typedef const char *(*http_server_get_callback_t)(request_t *req);

int http_server_init(uint16_t port);
void http_server_get(const char *path, http_server_get_callback_t cb);

#endif