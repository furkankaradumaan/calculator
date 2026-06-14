#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>
#include <stddef.h>
#include "ast.h"

ast_node_t *parse_expression(token_t **tokens, size_t n_tokens, bool subexpr);
ast_node_t *parse_term(token_t **tokens, size_t n_tokens);
ast_node_t *parse_unary(token_t **tokens, size_t n_tokens);
ast_node_t *parse_factor(token_t **tokens, size_t n_tokens);

#endif
