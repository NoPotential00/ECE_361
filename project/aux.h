#ifndef AUX_H
#define AUX_H
#include <stddef.h>
#include "fsm.h"
typedef struct aux aux_t;
aux_t *aux_create(void);
int aux_enqueue(aux_t *q, event_t command);
int aux_dequeue(aux_t *q, event_t *command);
int aux_peek(const aux_t *q, event_t *command);
size_t aux_count(const aux_t *q);
size_t aux_dropped(const aux_t *q);
int aux_is_empty(const aux_t *q);
int aux_is_full(const aux_t *q);
void aux_destroy(aux_t *q);
#endif
