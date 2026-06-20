#include <stdio.h>
#include <math.h>
#include "ast/ast.h"
#include "vector/vector.h"
#include "parser.tab.h"

// define flex function
int flex_lex(void);
int yyparse(void);
void print_tree(ast_node_t *node, int level);
double evaluate(ast_node_t *node);

vector_t *tokens = NULL;
ast_node_t *ast_root = NULL;

int main() {
        
        while (1) { 
                tokens = vector_create(1);
                printf("> ");
                int lex_res = flex_lex();

                int parse_res = yyparse(); // parse the tokens and create AST tree
                if (parse_res != 0) break;        

                double result = evaluate(ast_root);
                printf("%.2f\n", result);

                ast_free(ast_root);
                ast_root = NULL;

                vector_free(tokens);
        }
        return 0;
}

double evaluate(ast_node_t *node) {
        if (!ast_root) return 0.00;
        if (ast_get_type(node) == NODE_NUMBER) return ast_get_number(node);
        
        double left = evaluate(ast_get_left(node));
        double right = evaluate(ast_get_right(node));
        switch (ast_get_op(node)) {
                case PLUS: return left + right;
                case MINUS: return left - right;
                case MULT: return left * right;
                case DIV: return left / right;
                case POWER: return pow(left, right);
                default: return 0;
        }
}
