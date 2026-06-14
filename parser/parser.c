#include <stdbool.h>
#include <stdio.h>
#include "../headers/ast.h"
#include "../headers/parser.h"
#include "../headers/tokenizer.h"

static size_t current_position = 0;

ast_node_t *parse_expression(token_t **tokens, size_t n_tokens, bool subexpr) {
        if (!tokens || n_tokens == 0) return NULL;

        // reset
        if (!subexpr) current_position = 0;

        ast_node_t *left_term = parse_term(tokens, n_tokens);
        if (!left_term) return NULL;
        
        while (current_position < n_tokens) {
                token_t *op_token = tokens[current_position];
                TokenType op_type = token_get_type(op_token);
                
                if (op_type == PARENTH_CLOSED) {
                        current_position++;
                        break;
                }
                if (op_type != PLUS && op_type != MINUS) break;

                current_position++; // skip operator

                ast_node_t *right_term = parse_term(tokens, n_tokens);
                if (right_term == NULL) {
                        fprintf(stderr, "Syntax error: Term couldn't found after operator\n");
                        ast_node_destroy(left_term);
                        return NULL;
                }

                ast_node_t *combined = ast_node_create(op_token, left_term, right_term);
                left_term = combined;
        }

        return left_term;
}

ast_node_t *parse_term(token_t **tokens, size_t n_tokens) {
        if (current_position >= n_tokens) return NULL;

        ast_node_t *left_unary = parse_unary(tokens, n_tokens);

        while (current_position < n_tokens) {
                token_t *op_token = tokens[current_position];
                TokenType op_type = token_get_type(op_token);

                if (op_type != MULT && op_type != DIVISION) break;
                current_position++;

                ast_node_t *right_unary = parse_unary(tokens, n_tokens);
                if (right_unary == NULL) {
                        fprintf(stderr, "Expected operand but couldn't found\n");
                        ast_node_destroy(left_unary);
                        return NULL;
                }

                ast_node_t *combined = ast_node_create(op_token, left_unary, right_unary);
                left_unary = combined;
        }

        return left_unary;
}

ast_node_t *parse_unary(token_t **tokens, size_t n_tokens) {
        if (current_position >= n_tokens) return NULL;

        token_t *current_token = tokens[current_position];
        TokenType type = token_get_type(current_token);

        if (type == MINUS || token_get_type(current_token) == PLUS) {
                current_position++;

                ast_node_t *child = parse_unary(tokens, n_tokens);
                if (!child) {
                        return NULL;
                }
                return ast_node_create(current_token, child, NULL);
        }
        return parse_factor(tokens, n_tokens);
}

ast_node_t *parse_factor(token_t **tokens, size_t n_tokens) {
        if (current_position >= n_tokens) {
                fprintf(stderr, "Syntax error: Unexpected end of input\n");
                return NULL;
        }

        token_t *current_token = tokens[current_position];
        TokenType type = token_get_type(current_token);
        if (type == NUMBER) {
                current_position++;
                return ast_node_create(current_token, NULL, NULL);
        } else if (type == PARENTH_OPEN) {
                current_position++;
                return parse_expression(tokens, n_tokens, true);
        }

        fprintf(stderr, "A number was expected but got: %s\n", token_get_data(current_token));
        return NULL;
}
