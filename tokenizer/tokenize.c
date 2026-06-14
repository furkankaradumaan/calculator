#include <ctype.h>
#include <stdlib.h>
#include "../headers/tokenizer.h"
#include "../headers/mystring.h"

struct token {
    char *data;
    TokenType type;    
};

token_t *token_create(char *data, TokenType type) {
    token_t *token = (token_t *)malloc(sizeof(token_t));
    if (!token) return NULL;
    
    token->data = data;
    token->type = type;

    return token;
}

void token_destroy(token_t *token) {
    if (!token) return;
    if (token->data) free(token->data);
    free(token);
}

const char *token_get_data(const token_t *token) {
    return token->data;
}

TokenType token_get_type(const token_t *token) {
    return token->type;
}

token_t *read_next_token(const char *text) {
    static const char *input;
    static size_t position;

    if (text) {
        input = text;
        position = 0;
    }
    while (isspace(input[position])) position++;
    
    if (isdigit(input[position])) {
        string_t *str = string_create(1);
        while (isdigit(input[position])) {
            string_add_character(str, input[position++]);
        }
        char *data = string_get_data(str);
        string_destroy_out(str);
        return token_create(data, NUMBER);
    }

    string_t *string = string_create_init(&input[position], 1);
    char *data = string_get_data(string);
    if (input[position] == '(') { position++; return token_create(data, PARENTH_OPEN); }
    if (input[position] == ')') { position++; return token_create(data, PARENTH_CLOSED); }
    if (input[position] == '+') { position++; return token_create(data, PLUS); }
    if (input[position] == '-') { position++; return token_create(data, MINUS); }
    if (input[position] == '*') { position++; return token_create(data, MULT); }
    if (input[position] == '/') { position++; return token_create(data, DIVISION); }
    
    return NULL;
}

size_t token_get_type_size() {
    return sizeof(token_t);
}

token_t **tokenize(const char *text, size_t *n_tokens) {
    token_t **tokens = (token_t **)malloc(sizeof(token_t *));
    size_t capacity = 1;
    size_t size = 0;

    token_t *next_token = read_next_token(text);
    while (next_token) {
        if (capacity == size) {
            token_t **new_data = (token_t **)realloc(tokens, sizeof(token_t *) * capacity * 2);
            tokens = new_data;
            capacity *= 2;
        }
        tokens[size++] = next_token;
        next_token = read_next_token(NULL);
    }
    *n_tokens = size;

    return tokens;
}
