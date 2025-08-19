#include "ev_loop.h"
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT 8080

typedef struct ev_loop_t {
  int running;
  int sockfd;
  struct sockaddr_in address;
} ev_loop_t;

void __ev_loop_run(ev_loop_t *loop, ev_loop_handler *handler);

ev_loop_t *ev_loop_create() {
  printf("[ev_loop_create] creating\n");
  ev_loop_t *loop = malloc(sizeof(ev_loop_t));

  loop->sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (loop->sockfd < 0) {
    perror("Failed to create socket");
    exit(1);
  }

  loop->address.sin_family = AF_INET;
  loop->address.sin_port = htons(PORT);
  loop->address.sin_addr.s_addr = htonl(INADDR_ANY);
  printf("[ev_loop_create] created\n");
  return loop;
}

void ev_loop_start(ev_loop_t *loop, ev_loop_handler *handler) {
  printf("[ev_loop_start] starting\n");
  __ev_loop_run(loop, handler);
}

int ev_loop_is_running(ev_loop_t *loop) { return loop->running; }

void ev_loop_stop(ev_loop_t *loop) {
  printf("[ev_loop_stop] stopping\n");
  loop->running = 0;
  close(loop->sockfd);
  printf("[ev_loop_stop] stopped\n");
}

void ev_loop_destroy(ev_loop_t *loop) {
  if (loop != NULL) {
    printf("[ev_loop_destroy] destroying\n");
    free(loop);
    printf("[ev_loop_destroy] destroyed\n");
  } else {
    printf("[ev_loop_destroy] no loop to destroy\n");
  }
}

void __ev_loop_run(ev_loop_t *loop, ev_loop_handler *handler) {
  loop->running = 1;
  printf("[__ev_loop_run] running: %d\n", loop->running);
  printf("[__ev_loop_run] calling handler\n");
  while (loop->running) {
    handler(loop->sockfd);
  }
}
