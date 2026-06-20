#ifndef TOKEN_H
#define TOKEN_H

typedef struct _token token_t;

token_t *token_create(char *data, int token_type);
void token_free(token_t *token);
char *token_data(token_t *token);
int token_type(token_t *token);

#endif
