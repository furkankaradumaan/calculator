#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stddef.h>

typedef struct token token_t;
typedef enum {
        NUMBER,
        PARENTH_OPEN,
        PARENTH_CLOSED,
        PLUS,
        MINUS,
        DIVISION,
        MULT
} TokenType;

token_t *token_create(char *data, TokenType type);
void token_destroy(token_t *token);
const char *token_get_data(const token_t *token);
TokenType token_get_type(const token_t *token);
token_t **tokenize(const char *text, size_t *n_tokens);
size_t token_get_type_size();

#endif
