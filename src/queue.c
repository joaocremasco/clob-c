#include "queue.h"
#include "item.h"
#include <complex.h>
#include <stddef.h>
#include <stdlib.h>
#define INITIAL_HEAP_CAPACITY 64

// Main Queue structure
struct queue {
  ITEM **data;
  size_t capacity;
  size_t size;
  HEAP_TYPE type;
};

QUEUE *queue_create(HEAP_TYPE type) {
  QUEUE *queue = (QUEUE *)malloc(sizeof(*queue));
  if (queue == NULL)
    return NULL;

  queue->data = (ITEM **)malloc(sizeof(ITEM *) * INITIAL_HEAP_CAPACITY);
  if (queue->data == NULL) {
    free(queue);
    return NULL;
  }

  queue->capacity = INITIAL_HEAP_CAPACITY;
  queue->size = 0;
  queue->type = type;

  return queue;
}

void queue_delete(QUEUE **queue_ptr) {
  if (queue_ptr == NULL || *queue_ptr == NULL)
    return;

  QUEUE *queue = *queue_ptr;
  for (size_t i = 0; i < queue->size; i++) {
    item_delete(&(queue->data[i]));
  }

  free(queue->data);
  free(queue);
  *queue_ptr = NULL;
}

static inline void swap_items(ITEM **a, ITEM **b) {
  ITEM *temp = *a;
  *a = *b;
  *b = temp;
}

static inline bool has_higher_priority(const QUEUE *queue, const ITEM *a,
                                       const ITEM *b) {
  double price_a = item_get_price(a);
  double price_b = item_get_price(b);

  if (price_a != price_b) {
    switch (queue->type) {
    case MAX_HEAP:
      return price_a > price_b;
    case MIN_HEAP:
      return price_a < price_b;
    }
  }
  return item_get_tick(a) < item_get_tick(b);
}

static inline size_t heap_parent(size_t i) { return (i - 1) / 2; }

static inline size_t heap_left(size_t i) { return 2 * i + 1; }

static inline size_t heap_right(size_t i) { return 2 * i + 2; }

static inline void fix_up(QUEUE *queue, size_t i) {
  ITEM *target = queue->data[i];
  while (i > 0) {
    size_t parent = heap_parent(i);
    if (!has_higher_priority(queue, target, queue->data[parent]))
      break;
    
    queue->data[i] = queue->data[parent];
    i = parent;
  }
  queue->data[i] = target;
}

bool queue_enqueue(QUEUE *queue, ITEM *item) {
  if (queue == NULL || item == NULL)
    return false;

  if (queue->size == queue->capacity) {
    size_t new_capacity = 2 * queue->capacity;
    ITEM **temp =
        (ITEM **)realloc(queue->data, sizeof(*queue->data) * new_capacity);
    if (temp == NULL)
      return false;
    queue->data = temp;
    queue->capacity = new_capacity;
  }

  queue->data[queue->size] = item;
  queue->size++;
  fix_up(queue, queue->size - 1);
  return true;
}

static inline void fix_down(QUEUE *queue, size_t i) {
  ITEM *target = queue->data[i];
  while (heap_left(i) < queue->size) {
    size_t left = heap_left(i);
    size_t right = left + 1;

    bool right_wins =
        right < queue->size &&
        has_higher_priority(queue, queue->data[right], queue->data[left]);

    size_t best_child = left + right_wins;

    if (!has_higher_priority(queue, queue->data[best_child], target))
      break;

    queue->data[i] = queue->data[best_child];
    i = best_child;
  }
  queue->data[i] = target;
}

ITEM *queue_dequeue(QUEUE *queue) {
  if (queue_is_empty(queue))
    return NULL;

  ITEM *root = queue->data[0];
  queue->data[0] = queue->data[queue->size - 1];
  queue->size--;

  if (queue->size > 0)
    fix_down(queue, 0);

  return root;
}

bool queue_is_empty(const QUEUE *q) { return (q == NULL || q->size == 0); }

size_t queue_size(const QUEUE *q) { return (q != NULL) ? q->size : 0; }

ITEM *queue_front(const QUEUE *q) {
  if (q == NULL || q->size == 0)
    return NULL;

  return q->data[0];
}
