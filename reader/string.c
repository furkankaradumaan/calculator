#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct string {
        char *data;
        size_t length;
        size_t capacity;
} string_t;

// Allocate new string_t, initialize the variables and return it.
string_t *string_create(size_t init_capacity) {
        string_t *string = malloc(sizeof(string_t));
        if (!string) return NULL;
        
        string->data = malloc(init_capacity + 1);
        if (!string->data) {
                free(string);
                return NULL;
        }
        string->capacity = init_capacity;
        string->length = 0;

        return string;
}

string_t *string_create_init(const char *initial_value, size_t size) {
        string_t *string = string_create(size + 1);
        strcpy(string->data, initial_value);
        string->length = size;

        return string;
}

// destroy the memory allocated for the fields of the strings (release the data variable)
// but not the memory allocated for the string struct itself
void string_destroy_inner(string_t *string) {
        if (!string || !string->data) return;

        free(string->data);
        string->length = 0;
        string->capacity = 0;
}

// release the string struct but not the pointers inside the struct.
// So, should keep the data pointer in another variable when doing this.
void string_destroy_out(string_t *string) {
        if (string) free(string);
}

// destroy the string struct completely
void string_destroy(string_t *string) {
        string_destroy_inner(string);
        string_destroy_out(string);
}

// double the capacity allocated for the string
static bool string_expand(string_t *string) {
        if (!string) return false; // nothing to expand
        char *data = realloc(string->data, string->capacity * 2 + 1);
        if (!data) return false;
        string->data = data;
        string->capacity *= 2;
        return true;
}

static bool string_is_full(string_t *string) {
        if (!string) return true;
        return string->capacity == string->length;
}

char *string_get_data(string_t *string) {
        if (string) return string->data;
        return NULL;
}

bool string_add_character(string_t *string, char character) {
        if (!string) return false;
        if (string_is_full(string) && !string_expand(string)) {
                return false;
        }
        
        if (character != '\0') {
                string->data[string->length++] = character;
                return string_add_character(string, '\0');
        } else {
                string->data[string->length] = character;
        }
        return true;
}
