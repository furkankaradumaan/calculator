#include <stdlib.h>
#include <string.h>

#include "../headers/hash_table.h"

struct pair {
        char *key;
        double val;
        struct pair *next;
};

struct hash_table {
        size_t capacity;
        struct pair **pairs;
};

// Generate an unsigned integer using given key
static size_t hash(const unsigned char *key) {
        unsigned long h = 5381;
        int c;
        
        while ((c = *key++)) {
            h = ((h << 5) + h) + c; 
        }
        
        return h;
} 

static struct pair *pair_create(const char *key, double val, struct pair *next) {
        struct pair *p = malloc(sizeof(struct pair));
        if (p == NULL) return NULL;

        p->key = strdup(key);
        if (p->key == NULL) { free(p); return NULL; }
        p->val = val;
        p->next = next;

        return p;
}

hash_table_t *hash_table_create(size_t capacity) {
        hash_table_t *table = malloc(sizeof(hash_table_t));
        if (!table) return NULL;
                
        table->pairs = calloc(sizeof(struct pair *), capacity);
        if (table->pairs == NULL) { free(table); return NULL; }

        table->capacity = capacity;

        return table;
}

// If the given key not in the map, add it.
// If it is already in the map update its value
void hash_table_add(hash_table_t *table, char *key, double value) {
        size_t idx = hash((unsigned char *)key) % table->capacity;
        
        if (table->pairs[idx] == NULL) {
                table->pairs[idx] = pair_create(key,  value, NULL);
                return;
        }
        struct pair *current = table->pairs[idx];
        while (current->next != NULL) {
                // just update the value
                if (strcmp(current->key, key) == 0) {
                        current->val = value;
                        return;
                }
                current = current->next; 
        }

        // The variable already exists, just update its value
        if (strcmp(current->key, key) == 0) current->val = value;
        else current->next = pair_create(key, value, NULL);
}

// Get the value of key
// Gives 0 if key couldn't found
double hash_table_get(hash_table_t *table, char *key) {
        size_t idx = hash((unsigned char *)key) % table->capacity;

        struct pair *current = table->pairs[idx];
        while (current != NULL && strcmp(current->key, key) != 0) {
                current = current->next;
        }

        if (current != NULL) return current->val;
        return 0.0;
}

void pair_chain_free(struct pair *p) {
        if (p == NULL) return; 
        if (p->next != NULL) pair_chain_free(p->next);
        if (p->key != NULL) free(p->key);
        free(p);
}

void hash_table_free(hash_table_t *table) {
        for (size_t i = 0; i < table->capacity; i++) {
                pair_chain_free(table->pairs[i]);
        }
        free(table);
}

