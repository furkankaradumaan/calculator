#ifndef AST_H
#define AST_H

#include "tokenizer.h"

typedef struct ast_node ast_node_t;

ast_node_t *ast_node_create(token_t *token, ast_node_t *left, ast_node_t *right);
ast_node_t *ast_node_get_left(ast_node_t *node);
ast_node_t *ast_node_get_right(ast_node_t *node);
TokenType ast_node_get_type(ast_node_t *node);
const char *ast_node_get_data(ast_node_t *node);
void ast_node_destroy(ast_node_t *heda);

        #endif // !PARSER_H
