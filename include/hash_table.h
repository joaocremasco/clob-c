#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>

typedef struct hash_table HASH_TABLE;

HASH_TABLE *ht_create(int capacity);
void ht_destroy(HASH_TABLE **ht);

bool ht_insert(HASH_TABLE *ht, int key, void *value);
void *ht_get(const HASH_TABLE *ht, int key);
bool ht_remove(HASH_TABLE *ht, int key);

#endif // !HASH_TABLE_H
