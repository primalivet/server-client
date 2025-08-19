#ifndef EV_LOOP_H
#define EV_LOOP_H

typedef struct ev_loop_t ev_loop_t;
typedef void (ev_loop_handler)(int);

ev_loop_t *ev_loop_create();
void ev_loop_start(ev_loop_t *loop, ev_loop_handler *handler);
int ev_loop_is_running(ev_loop_t *loop);
void ev_loop_stop(ev_loop_t *loop);
void ev_loop_destroy(ev_loop_t *loop);

#endif
