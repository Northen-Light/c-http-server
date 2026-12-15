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
   *  Process request bytes here
   *    http parser should parse the bytes 
   *    according to the spec.
   */
  
  char *message = "Hello from server!!!";

  int status = tcp_server_send(client_fd, message, strlen(message));
  printf("Server sent %lu bytes\n", strlen(message));
  printf("==========================================================================\n");
  return status;
}