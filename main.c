#include <stdio.h>
#include <math.h>
#include "headers/ast.h"
#include "headers/vector.h"
#include "headers/parser.tab.h"
#include "headers/hash_table.h"

#define MAX_VARIABLES 101LLU
#define LAST_VAL "ans"

// define flex function
int flex_lex(void);
int yyparse(void);
double evaluate(ast_node_t *node);

vector_t *tokens = NULL;
ast_node_t *ast_root = NULL;
hash_table_t *variable_table = NULL;

int main() {
        variable_table = hash_table_create(MAX_VARIABLES);
        while (1) { 
                tokens = vector_create(1);
                ast_root = NULL;

                printf("> ");
                flex_lex();

                if (yyparse() == 0 && ast_root != NULL) {
                        double result = evaluate(ast_root);
                        int type = ast_get_type(ast_root);
                        if (type != NODE_ASSIGN) printf("%.2f\n", result);

                        hash_table_add(variable_table, LAST_VAL, result);
                }

                if (ast_root != NULL) ast_free(ast_root);
                vector_free(tokens);
        }
        return 0;
}

bool is_integer(double val) {
        return fmod(val, 1.0) == 0.0;
}

double evaluate(ast_node_t *node) {
        if (!node) return 0.00;
        if (ast_get_type(node) == NODE_NUMBER) return ast_get_number(node);
        
        if (ast_get_type(node) == NODE_ASSIGN) {
                double rval = evaluate(ast_get_left(node));
                char *var_name = ast_get_var_name(node);
                hash_table_add(variable_table, var_name, rval);
                return rval;
        } else if (ast_get_type(node) == NODE_VARIABLE) {
                char *var_name = ast_get_var_name(node);
                return hash_table_get(variable_table, var_name);
        }
        
        switch (ast_get_op(node)) {
                case PLUS: return evaluate(ast_get_left(node)) + evaluate(ast_get_right(node));
                case MINUS: return evaluate(ast_get_left(node)) - evaluate(ast_get_right(node));
                case MULT: return evaluate(ast_get_left(node)) * evaluate(ast_get_right(node));
                case DIV: return evaluate(ast_get_left(node)) / evaluate(ast_get_right(node));
                case POWER: return pow(evaluate(ast_get_left(node)), evaluate(ast_get_right(node)));
                case FACTORIAL: {
                                        double operand = evaluate(ast_get_left(node));
                                        if (operand < 0 || !is_integer(operand)) {
                                                fprintf(stderr, "Invalid operand for factorial");
                                                return 0.0;
                                        }
                                        return tgamma((int)operand + 1);
                                }
                case SIN: return sin(evaluate(ast_get_left(node)) * (M_PI / 180.0));
                case COS: return cos(evaluate(ast_get_left(node)) * (M_PI / 180.0));
                case TAN: return tan(evaluate(ast_get_left(node)) * (M_PI / 180.0));
        }

        return 0.00;
}
