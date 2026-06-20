#include "../headers/vector.h"
#include "../headers/token.h"
#include <stdbool.h>
#include <stdlib.h>

struct vector {
        token_t **tokens;
        size_t capacity;
        size_t length;
};

static bool vector_is_full(vector_t *vector) {
        return vector->length == vector->capacity;
}

static bool vector_double_cap(vector_t *vector) {
        if (!vector) return false;
        
        size_t new_capacity = vector->capacity * 2;
        token_t **new_tokens = realloc(vector->tokens, sizeof(token_t *) * new_capacity);
        if (new_tokens == NULL) return false;

        vector->tokens = new_tokens;
        vector->capacity = new_capacity;

        return true;
}

vector_t *vector_create(size_t init_capacity) {
        if (init_capacity == 0) init_capacity = 1;

        vector_t *vector = malloc(sizeof(vector_t));
        if (vector == NULL) return NULL;

        vector->tokens = malloc(sizeof(token_t *) * init_capacity);
        if (vector->tokens == NULL) { free(vector); return NULL; }

        vector->capacity = init_capacity;
        vector->length = 0;

        return vector;
}

bool vector_add(vector_t *vector, token_t *token) {
        if (!vector || !token) return false;
        
        if (vector_is_full(vector)) {
                if (!vector_double_cap(vector)) {
                        return false;
                }
        }

        vector->tokens[vector->length++] = token;

        return true;
}

token_t *vector_get(vector_t *vector, size_t idx) {
        if  (!vector || idx >= vector->length) return NULL;
        else return vector->tokens[idx];
}

size_t vector_size(vector_t *vector) {
        if (!vector) return 0;
        else return vector->length;
}

size_t vector_capacity(vector_t *vector) {
        if (!vector) return 0;
        else return vector->capacity;
}

void vector_free(vector_t *vector) {
        if (!vector) return;
        
        for (size_t i = 0; i < vector->length; i++) {
                token_free(vector->tokens[i]);
        }
        free(vector->tokens);
        free(vector);
}
