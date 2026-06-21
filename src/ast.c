#include <stdlib.h>
#include <string.h>

#include "../headers/ast.h"

struct _ast_node {
        ASTNodeType node_type;
        union {
                double num;
                int op;
                char *var;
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

ast_node_t *ast_create_assignment(int assign_type, const char *var, ast_node_t *expression) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        if (!node) return NULL;

        node->node_type = assign_type;
        node->data.var = strdup(var);
        if (node->data.var == NULL) { free(node); return NULL; }
        node->left = expression;
        node->right = NULL;

        return node;
}

ast_node_t *ast_create_variable_read(const char *var) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        if (!node) return NULL;

        node->node_type = NODE_VARIABLE;
        node->data.var = strdup(var);
        if (node->data.var == NULL) { free(node); return NULL; }
        node->left = NULL;
        node->right = NULL;
        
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
        
        if (node->node_type == NODE_VARIABLE || node->node_type == NODE_ASSIGN) {
                if (node->data.var != NULL) free(node->data.var);
        }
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

char *ast_get_var_name(ast_node_t *node) {
        if (!node) return NULL;
        return node->data.var;
}
