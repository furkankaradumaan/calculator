#include <stdlib.h>

#include "../headers/ast.h"

struct _ast_node {
        ASTNodeType node_type;
        union {
                double num;
                int op;
        } data;
        struct _ast_node *left;
        struct _ast_node *right;
};

ast_node_t *ast_create_number(double val) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        if (!node) return NULL;

        node->node_type = NODE_NUMBER;
        node->data.num = val;
        node->left = node->right = NULL;

        return node;
}

ast_node_t *ast_create_op(int op, ast_node_t *left, ast_node_t *right) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        if (!node) return NULL;
        
        node->node_type = NODE_OP;
        node->data.op = op;
        node->left = left;
        node->right = right;
        
        return node;
}

void ast_free(ast_node_t *node) {
        if (!node) return;

        if (node->left) ast_free(node->left);
        if (node->right) ast_free(node->right);
        free(node);
}

double ast_get_number(ast_node_t *node) {
        if (!node || node->node_type != NODE_NUMBER) return 0; 
        return node->data.num;
}

int ast_get_type(ast_node_t *node) {
        if (!node) return -1;
        return node->node_type;
}

ast_node_t *ast_get_left(ast_node_t *node) {
        if (node) return node->left;
        return NULL;
}

ast_node_t *ast_get_right(ast_node_t *node) {
        if (node) return node->right;
        return NULL;
}

int ast_get_op(ast_node_t *node) {
        if (!node) return -1;
        return node->data.op;
}
