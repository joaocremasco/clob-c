#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>
#include "item.h"

// Opaque type (strict encapsulation)
typedef struct queue QUEUE;
typedef enum { MAX_HEAP, MIN_HEAP } HEAP_TYPE;

/* --- Creation and Destruction --- */
QUEUE *queue_create(HEAP_TYPE type);
void queue_delete(QUEUE **queue_ptr);

/* --- Main Operations --- */
bool queue_enqueue(QUEUE *queue, ITEM *item);
ITEM *queue_dequeue(QUEUE *queue);
ITEM *queue_front(const QUEUE *queue);

/* --- Queries --- */
bool queue_is_empty(const QUEUE *queue);
size_t queue_size(const QUEUE *queue);

#endif
