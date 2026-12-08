#define _POSIX_C_SOURCE 200809L

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "bench_common.h"
#include "queue.h"

enum { ORDER_COUNT = 10000, PRICE_LEVELS = 100 };

static bool fill_queue(QUEUE *queue) {
  for (int id = 0; id < ORDER_COUNT; ++id) {
    double price = 100 + id % PRICE_LEVELS;
    ITEM *item = item_create(id, PURCHASE, price, 1);
    if (!queue_enqueue(queue, item)) {
      item_delete(&item);
      return false;
    }
  }
  return true;
}

static bool check_order(ITEM *const *removed) {
  int position = 0;
  for (int level = PRICE_LEVELS - 1; level >= 0; --level) {
    for (int id = level; id < ORDER_COUNT; id += PRICE_LEVELS) {
      if (removed[position] == NULL || item_get_id(removed[position]) != id)
        return false;
      ++position;
    }
  }
  return true;
}

int main(void) {
  QUEUE *queue = queue_create(MAX_HEAP);
  ITEM **removed = malloc(ORDER_COUNT * sizeof(*removed));
  if (queue == NULL || removed == NULL || !fill_queue(queue)) {
    fprintf(stderr, "Could not prepare the benchmark.\n");
    queue_delete(&queue);
    free(removed);
    return EXIT_FAILURE;
  }

  // Start timing here.
  uint64_t start_ns = now_ns();
  for (int i = 0; i < ORDER_COUNT; ++i)
    removed[i] = queue_dequeue(queue);
  uint64_t total_ns = now_ns() - start_ns;
  // Stop timing here.

  bool valid = check_order(removed);
  for (int i = 0; i < ORDER_COUNT; ++i)
    item_delete(&removed[i]);
  free(removed);
  queue_delete(&queue);

  if (!valid) {
    fprintf(stderr, "Orders came out in the wrong sequence.\n");
    return EXIT_FAILURE;
  }
  printf("Verified %d removals in price-time order.\n", ORDER_COUNT);
  printf("Total time: %.3f ms\n", total_ns / 1000000.0);
  return EXIT_SUCCESS;
}
