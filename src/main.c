#include "tcp_server.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int on_receive_callback(int client_fd, char *buffer, size_t length);

int main(void) {
  tcp_server_set_receive_callback(on_receive_callback);
  int status = tcp_server_init(8080);
  
  if (status == -1) {
    printf("error = %d\n", errno);
  }

  return 0;
}

static int on_receive_callback(int client_fd, char *buffer, size_t length) {
  printf("\nServer received %zd bytes\n\n", length);
  printf("Received = ");
  fwrite(buffer, 1, length, stdout);
  printf("\n\n");
  
  /**
   *    Process request bytes here
   *    http parser should parse the bytes 
   *    according to the spec.
   */

  const char *response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=UTF-8\r\n"
    "Content-Length: 126\r\n"
    "Connection: close\r\n"
    "\r\n"
    "<!DOCTYPE html>\n"
    "<html lang=\"en\">\n"
    "<head>\n"
    "  <title>Example Page</title>\n"
    "</head>\n"
    "<body>\n"
    "  <h1>Hello, World!</h1>\n"
    "</body>\n"
    "</html>\n";
  

  int status = tcp_server_send(client_fd, response, strlen(response));
  printf("Server sent %lu bytes\n", strlen(response));
  printf("==========================================================================\n");
  return status;
}