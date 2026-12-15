#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

int main(int argc, char *argv[]) {
  struct timespec start, end;

  clock_gettime(CLOCK_MONOTONIC, &start);

  int client_fd = socket(PF_INET, SOCK_STREAM, 0);
  if (client_fd == -1) {
    goto cleanup;
  }

  struct sockaddr_in addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080)
  };

  int status = inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
  if (status == -1) {
    goto cleanup;
  }

  status = connect(client_fd, (const struct sockaddr *)&addr, sizeof(addr));
  if (status == -1) {
    goto cleanup;
  }
  
  ssize_t n = send(client_fd, argv[1], strlen(argv[1]), 0);
  if (n == -1) {
    goto cleanup;
  }

  printf("Send %zd bytes\n", n);

  shutdown(client_fd, SHUT_WR);

  char buf[1024];

  if ((n = recv(client_fd, buf, sizeof(buf), 0)) > 0) {
    printf("Received %zd bytes from server\n", n);
    fwrite(buf, 1, n, stdout);
    printf("\n");
  }

   if (n == -1) {
    goto cleanup;
  }

  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed_ms = ((end.tv_sec - start.tv_sec) * 1000.0 + 
                      (end.tv_nsec - start.tv_nsec) / 1000000.0);
  printf("Time taken : %0.6fms\n", elapsed_ms);

  cleanup:
    if (errno) printf("Error = %d\n", errno);
    close(client_fd);
    printf("==========================================================================\n");

  return 0;
}
