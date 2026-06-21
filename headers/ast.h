#ifndef AST_H
#define AST_H

typedef struct _ast_node ast_node_t;

typedef enum {
        NODE_NUMBER,
        NODE_OP,
        NODE_ASSIGN,
        NODE_VARIABLE,
        NODE_ASSIGN_INC,
        NODE_ASSIGN_DEC
} ASTNodeType;

ast_node_t *ast_create_number(double val);
ast_node_t *ast_create_assignment(int assign_type, const char *var, ast_node_t *expression);
ast_node_t *ast_create_variable_read(const char *var);
ast_node_t *ast_create_op(int op, ast_node_t *left, ast_node_t *right);
void ast_free(ast_node_t *node);
double ast_get_number(ast_node_t *node);
int ast_get_op(ast_node_t *node);
int ast_get_type(ast_node_t *node);
char *ast_get_var_name(ast_node_t *node);
ast_node_t *ast_get_left(ast_node_t *node);
ast_node_t *ast_get_right(ast_node_t *node);

#endif
