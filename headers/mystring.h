#ifndef STRING_H
#define STRING_H

#include <stdbool.h>
#include <stddef.h>

typedef struct string string_t;

string_t *string_create(size_t init_capacity);
string_t *string_create_init(const char *initial_value, size_t size);
void string_destroy_inner(string_t *string);
void string_destroy_out(string_t *string);
void string_destroy(string_t *string);
char *string_get_data(string_t *string);
bool string_add_character(string_t *string, char character);

#endif // !STRING_H
