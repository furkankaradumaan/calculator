#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stddef.h>

typedef struct hash_table hash_table_t;

hash_table_t *hash_table_create(size_t capacity);
void hash_table_add(hash_table_t *table, char *key, double value);
double hash_table_get(hash_table_t *table, char *key);
void hash_table_free(hash_table_t *table);

#endif
