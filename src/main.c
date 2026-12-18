#include "http_server.h"
#include <errno.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

static const char *root_path_handler (request_t *request);
static const char *game_path_handler (request_t *request);
static const char *error_handler (request_t *request);

static const char *internal_server_error_reponse = "HTTP/1.1 500 Internal Server Error\r\n"
    "Content-Type: text/plain; charset=UTF-8\r\n"
    "Content-Length: 21\r\n"
    "Connection: close\r\n"
    "\r\n"
    "Internal Server Error";

static const char *resource_not_found_response = "HTTP/1.1 404 Not Found\r\n"
    "Content-Type: text/plain; charset=UTF-8\r\n"
    "Content-Length: 9\r\n"
    "Connection: close\r\n"
    "\r\n"
    "Not Found";

static const uint8_t success_header_response_length = 128;

int main(void) {
  http_server_get("/", root_path_handler);
  http_server_get("/game", game_path_handler);
  http_server_get("/not-found", error_handler);

  int status = http_server_init(8080);

  if (status == -1) {
    printf("%d\n", errno);
    int status = http_server_init(8081);

    if (status == -1) {
      printf("%d\n", errno);
    }
  }
  return 0;
}

static const char *root_path_handler (request_t *request) {
  #ifdef DEBUG
    printf("method : %d\n", request -> method);
    printf("pathname : %s\n", request -> pathname);
    printf("protocol : %s\n", request -> protocol);
    printf("Host : %s\n", (char*)string_key_map_find(request -> headers_map, "Host"));
    printf("Connection : %s\n", (char*)string_key_map_find(request -> headers_map, "Connection"));
    printf("sec-ch-ua-platform : %s\n", (char*)string_key_map_find(request -> headers_map, "sec-ch-ua-platform"));
    printf("User-Agent : %s\n", (char*)string_key_map_find(request -> headers_map, "User-Agent"));
    printf("\n\n");
  #endif

  int fd = open("./static/index.html", O_RDONLY);
  if (fd == -1) {
    return internal_server_error_reponse;
  }

  struct stat st;
  int status = fstat(fd, &st);

  if (status == -1) {
    close(fd);
    return internal_server_error_reponse;
  }

  uint64_t len = success_header_response_length + st.st_size;
  char *response = malloc(len);

  int header_len = snprintf(response, len, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: %lld\r\n"
        "Connection: close\r\n"
        "\r\n", st.st_size);
  
  uint64_t b_offset = header_len;
  uint64_t bytes_read = 0;

  while ((bytes_read = read(fd, response + b_offset, len - b_offset)) > 0) {
    b_offset += bytes_read;
  }

  close(fd);

  return response;
}

static const char *game_path_handler (request_t *request) {
  #ifdef DEBUG
    printf("method : %d\n", request -> method);
    printf("pathname : %s\n", request -> pathname);
    printf("protocol : %s\n", request -> protocol);
    printf("Host : %s\n", (char*)string_key_map_find(request -> headers_map, "Host"));
    printf("Connection : %s\n", (char*)string_key_map_find(request -> headers_map, "Connection"));
    printf("sec-ch-ua-platform : %s\n", (char*)string_key_map_find(request -> headers_map, "sec-ch-ua-platform"));
    printf("User-Agent : %s\n", (char*)string_key_map_find(request -> headers_map, "User-Agent"));
    printf("\n\n");
  #endif

  int fd = open("./static/game.html", O_RDONLY);
  if (fd == -1) {
    return internal_server_error_reponse;
  }

  struct stat st;
  int status = fstat(fd, &st);

  if (status == -1) {
    close(fd);
    return internal_server_error_reponse;
  }

  uint64_t len = success_header_response_length + st.st_size;
  char *response = malloc(len);

  int header_len = snprintf(response, len, 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html; charset=UTF-8\r\n"
        "Content-Length: %lld\r\n"
        "Connection: close\r\n"
        "\r\n", st.st_size);
  
  uint64_t b_offset = header_len;
  uint64_t bytes_read = 0;

  while ((bytes_read = read(fd, response + b_offset, len - b_offset)) > 0) {
    b_offset += bytes_read;
  }

  close(fd);

  return response;
}

static const char *error_handler (request_t *request) {
  #ifdef DEBUG
    printf("method : %d\n", request -> method);
    printf("pathname : %s\n", request -> pathname);
    printf("protocol : %s\n", request -> protocol);
    printf("Host : %s\n", (char*)string_key_map_find(request -> headers_map, "Host"));
    printf("Connection : %s\n", (char*)string_key_map_find(request -> headers_map, "Connection"));
    printf("sec-ch-ua-platform : %s\n", (char*)string_key_map_find(request -> headers_map, "sec-ch-ua-platform"));
    printf("User-Agent : %s\n", (char*)string_key_map_find(request -> headers_map, "User-Agent"));

    printf("\n\n");
  #endif

  return resource_not_found_response;
}