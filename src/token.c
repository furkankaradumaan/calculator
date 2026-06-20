#include "../headers/token.h"
#include <stdlib.h>
#include <string.h>

struct _token {
        char *data;
        int type;
};

token_t *token_create(char *data, int type) {
        token_t *token = malloc(sizeof(token_t));

        if (token == NULL) return NULL;
        
        token->data = strdup(data);
        if (token->data == NULL) { free(token); return NULL; }

        token->type = type;

        return token;
}

void token_free(token_t *token) {
        if (!token) return;

        if (token->data) free(token->data);
        free(token);
}

char *token_data(token_t *token) {
        return token->data;
}

int token_type(token_t *token) {
        return token->type;
}
