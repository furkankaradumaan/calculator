#include <stdio.h>
#include <math.h>
#include "headers/ast.h"
#include "headers/vector.h"
#include "headers/parser.tab.h"

// define flex function
int flex_lex(void);
int yyparse(void);
double evaluate(ast_node_t *node);

vector_t *tokens = NULL;
ast_node_t *ast_root = NULL;

int main() {
        
        while (1) { 
                tokens = vector_create(1);
                ast_root = NULL;

                printf("> ");
                flex_lex();

                if (yyparse() == 0 && ast_root != NULL) {
                        double result = evaluate(ast_root);
                        printf("%.2f\n", result);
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
        
        double left = evaluate(ast_get_left(node));
        double right = evaluate(ast_get_right(node));
        switch (ast_get_op(node)) {
                case PLUS: return left + right;
                case MINUS: return left - right;
                case MULT: return left * right;
                case DIV: return left / right;
                case POWER: return pow(left, right);
                case FACTORIAL: {
                                        if (left < 0 || !is_integer(left)) {
                                                fprintf(stderr, "Invalid operand for factorial");
                                                return 0.0;
                                        }
                                        return tgamma((int)left + 1);
                                }
                case SIN: return sin(left * (M_PI / 180.0));
                case COS: return cos(left * (M_PI / 180.0));
                case TAN: return tan(left * (M_PI / 180.0));
                default: return 0;
        }
}
