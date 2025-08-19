#include "ev_loop.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

void handler(int fd) {
  printf("[handler] called with file descriptor: %d\n", fd);
  char *response = "HTTP/1.1 200 OK\r\n"
                   "Content-Type: text/html\r\n"
                   "Content-Length: 19\r\n"
                   "\r\n"
                   "Hello from handler!";
  printf("Sending response to socket: %d\n", fd);
  int bytes_written = write(fd, response, strlen(response));
  if (bytes_written < 0) {
    perror("Failed to write to socket");
  }
}

ev_loop_t *loop;

void sigint_handler(int sig) {
  if (sig == SIGINT) {
    printf("\nShutting down gracefully\n");
    ev_loop_stop(loop);
    ev_loop_destroy(loop);
    exit(0);
  }
}

int main() {
  signal(SIGINT, sigint_handler);
  loop = ev_loop_create();
  ev_loop_start(loop, (ev_loop_handler *)handler);

  return 0;
}

