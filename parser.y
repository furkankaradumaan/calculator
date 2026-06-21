%{
// Everything in this block will be copied
// at the top of the C file that will be generated
#include <stdio.h>
#include <stdlib.h>
#include "token.h"
#include "vector.h"
#include "ast.h"

int flex_lex(void);
int yylex(void); // Bison will call this function to get next token each time.
void yyerror(const char *s); // this will be called in the case of an error

size_t current_token_index = 0;
extern vector_t *tokens; 

extern ast_node_t *ast_root;

%}

// This is Bison's memory type.
// The rules will give us 'double' when type is a number
// and give us a 'ast_node_t *' when the node is an operator.
%union {
        double num;
        ast_node_t *ast;
        char *var;
}

// Token definitions
// If the token is a number, its value will be written in 'num' field
%token <num> NUMBER
%token <var> IDENTIFIER
%token PLUS MINUS MULT DIV PARENT_OPEN PARENT_CLOSED POWER 
%token EXIT FACTORIAL
%token SIN COS TAN
%token ASSIGNMENT
%token INCREMENT DECREMENT

// Define the operator precedence rules
%left ASSIGNMENT
%left PLUS MINUS
%left MULT DIV
%right POWER
%right UNARY FACTORIAL SIN COS TAN

// Return type of rules
// Tell that the expression rule will return the 'ast' node
%type <ast> expression
%type <ast> assignment // For = symbol

%%

program:
       expression { ast_root = $1; }
       | assignment { ast_root = $1; }
       | EXIT { ast_free(ast_root); vector_free(tokens); exit(0); }
       ;

assignment:
        IDENTIFIER ASSIGNMENT expression {
                $$ = ast_create_assignment(NODE_ASSIGN, $1, $3);
        }
        
        | IDENTIFIER ASSIGNMENT assignment {
                $$ = ast_create_assignment(NODE_ASSIGN, $1, $3);
        }
        
        | IDENTIFIER INCREMENT expression {
                $$ = ast_create_assignment(NODE_ASSIGN_INC, $1, $3);
        }

        | IDENTIFIER DECREMENT expression {
                $$ = ast_create_assignment(NODE_ASSIGN_DEC, $1, $3);
        }
        ;

expression:
        NUMBER {
                // Expression may consists of just number
                $$ = ast_create_number($1);
        }
        
        | IDENTIFIER {
                $$ = ast_create_variable_read($1);
        }

        | expression PLUS expression {
                // expr + expr
                $$ = ast_create_op(PLUS, $1, $3);
        }

        | expression MINUS expression {
                $$ = ast_create_op(MINUS, $1, $3);
        }

        | expression MULT expression {
                $$ = ast_create_op(MULT, $1, $3);
        }

        | expression DIV expression {
                $$ = ast_create_op(DIV, $1, $3);
        }
        
        | PARENT_OPEN expression PARENT_CLOSED {
                $$ = $2;
        }

        | PLUS expression %prec UNARY {
                $$ = $2;
        }

        | MINUS expression %prec UNARY {
                $$ = ast_create_op(MINUS, ast_create_number(0), $2);
        }

        | expression POWER expression{
                $$ = ast_create_op(POWER, $1, $3);
        }
        | expression FACTORIAL {
                $$ = ast_create_op(FACTORIAL, $1, NULL);
        }
        
        | SIN PARENT_OPEN expression PARENT_CLOSED {
                $$ = ast_create_op(SIN, $3, NULL);
        }

        | COS PARENT_OPEN expression PARENT_CLOSED {
                $$ = ast_create_op(COS, $3, NULL);
        }

        | TAN PARENT_OPEN expression PARENT_CLOSED {
                $$ = ast_create_op(TAN, $3, NULL);
        }
        ;

%%

void yyerror(const char *msg) {
        fprintf(stderr, "Error: %s\n", msg);
}

int yylex(void) {
        if (current_token_index >= vector_size(tokens)) {
                current_token_index = 0; // reset
                return 0; // end
        }
        token_t *token = vector_get(tokens, current_token_index);
        current_token_index++;
        
        if (token_type(token) == NUMBER) {
                yylval.num = atof(token_data(token));
        } else if (token_type(token) == IDENTIFIER) {
                yylval.var = token_data(token);
        }

        return token_type(token);
}
