#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "hash_table.h"

typedef enum { SLOT_EMPTY = 0, SLOT_OCCUPIED } SLOT_STATE;

typedef struct hash_entry HASH_ENTRY;

struct hash_entry {
  int key;
  void *value;
  SLOT_STATE state;
};

struct hash_table {
  HASH_ENTRY *entries;
  size_t capacity;
  size_t size;
  size_t mask;
};

HASH_TABLE *ht_create(int capacity) {
  if (capacity <= 0 || (capacity & (capacity - 1)) != 0)
    return NULL;

  HASH_TABLE *ht = (HASH_TABLE *)malloc(sizeof(*ht));
  if (ht == NULL)
    return NULL;

  ht->entries = (HASH_ENTRY *)calloc(capacity, sizeof(*ht->entries));
  if (ht->entries == NULL) {
    free(ht);
    return NULL;
  }

  ht->capacity = capacity;
  ht->size = 0;
  ht->mask = capacity - 1;

  return ht;
}

void ht_destroy(HASH_TABLE **ht) {
  if (ht == NULL || *ht == NULL)
    return;

  free((*ht)->entries);
  free(*ht);
  *ht = NULL;
}

static inline uint64_t bit_mixer(uint64_t key) {
  key ^= key >> 33;
  key *= 0xff51afd7ed558ccdULL;
  key ^= key >> 33;
  return key;
}

bool ht_insert(HASH_TABLE *ht, int key, void *value) {
  if (ht == NULL || value == NULL)
    return false;

  if (ht->size >= ht->capacity)
    return false;

  size_t index = bit_mixer(key) & ht->mask;

  while (ht->entries[index].state == SLOT_OCCUPIED) {
    if (ht->entries[index].key == key) {
      ht->entries[index].value = value;
      return true;
    }

    index = (index + 1) & ht->mask;
  }

  ht->entries[index].key = key;
  ht->entries[index].value = value;
  ht->entries[index].state = SLOT_OCCUPIED;
  ht->size++;

  return true;
}

void *ht_get(const HASH_TABLE *ht, int key) {
  if (ht == NULL)
    return NULL;

  size_t index = bit_mixer(key) & ht->mask;

  while (ht->entries[index].state != SLOT_EMPTY) {
    if (ht->entries[index].state == SLOT_OCCUPIED &&
        ht->entries[index].key == key)
      return ht->entries[index].value;
    index = (index + 1) & ht->mask;
  }

  return NULL;
}

static inline void swap_entries(HASH_ENTRY *a, HASH_ENTRY *b) {
  HASH_ENTRY temp = *a;
  *a = *b;
  *b = temp;
}

static inline bool can_swap(size_t i, size_t j, size_t k) {
  return (j >= k) ? (i >= k && i < j) : (i >= k || i < j);
}

bool ht_remove(HASH_TABLE *ht, int key) {
  if (ht == NULL || ht->size == 0)
    return false;

  size_t index = bit_mixer(key) & ht->mask;
  size_t start = index;

  while (ht->entries[index].state != SLOT_EMPTY) {
    if (ht->entries[index].state == SLOT_OCCUPIED &&
        ht->entries[index].key == key)
      break;

    index = (index + 1) & ht->mask;

    if (index == start)
      return false;
  }

  if (ht->entries[index].state == SLOT_EMPTY)
    return false;

  size_t i = index;
  size_t j = (i + 1) & ht->mask;

  while (j != index && ht->entries[j].state == SLOT_OCCUPIED) {
    size_t ideal_hash = bit_mixer(ht->entries[j].key) & ht->mask;

    if (can_swap(i, j, ideal_hash)) {
      swap_entries(&ht->entries[i], &ht->entries[j]);
      i = j;
    }

    j = (j + 1) & ht->mask;
  }

  ht->entries[i].state = SLOT_EMPTY;
  ht->entries[i].value = NULL;
  ht->entries[i].key = 0;
  ht->size--;

  return true;
}
