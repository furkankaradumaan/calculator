#ifndef VECTOR_H
#define VECTOR_H

#include <stdbool.h>
#include "../token/token.h"
#include <stddef.h>

typedef struct vector vector_t;

vector_t *vector_create(size_t init_capacity);
void vector_free(vector_t *vector);
bool vector_add(vector_t *vector, token_t *token);
token_t *vector_get(vector_t *vector, size_t idx);
size_t vector_size(vector_t *vector);
size_t vector_capacity(vector_t *vector);

#endif
