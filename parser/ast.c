#include <stdlib.h>
#include <string.h>
#include "../headers/parser.h"

struct ast_node {
        token_t *token;
        ast_node_t *left;
        ast_node_t *right;
};

ast_node_t *ast_node_create(token_t *token, ast_node_t *left, ast_node_t *right) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        if (node == NULL) return NULL;

        node->token = malloc(token_get_type_size());
        if (!token) { free(node); return NULL; }
        memcpy(node->token, token, token_get_type_size());

        node->left = left;
        node->right = right;

        return node;
}

ast_node_t *ast_node_get_left(ast_node_t *node) {
        if (!node) return NULL;
        return node->left;
}

ast_node_t *ast_node_get_right(ast_node_t *node) {
        if (!node) return NULL;
        return node->right;
}

TokenType ast_node_get_type(ast_node_t *node) {
        return token_get_type(node->token);
}

void ast_node_destroy(ast_node_t *head) {
        if (!head) return;
        
        ast_node_t *left = ast_node_get_left(head);
        ast_node_t *right = ast_node_get_right(head);

        if (left) {
                ast_node_destroy(left);
        }
        if (right) {
                ast_node_destroy(right);
        }
        
        if (head->token) free(head->token);
        free(head);
}

const char *ast_node_get_data(ast_node_t *node) {
        return token_get_data(node->token);
}

