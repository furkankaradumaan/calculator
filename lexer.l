%{

#include "ast.h"
#include "token.h"
#include "parser.tab.h"
#include "vector.h"

extern vector_t *tokens;
%}

%option prefix="flex_"

%%

"exit"                  {
                                token_t *token = token_create(yytext, EXIT);
                                vector_add(tokens, token);
                                return 0;
                        }

"="                     {
                                token_t *token = token_create(yytext, ASSIGNMENT);
                                vector_add(tokens, token);
                        }

"+="                    {
                                token_t *token = token_create(yytext, INCREMENT);
                                vector_add(tokens, token);
                        }

"-="                    {
                                token_t *token = token_create(yytext, DECREMENT);
                                vector_add(tokens, token);
                        }

[ \t\r]                 {
                                // skip white space and tabs       
                        }

"\n"                    {
                                return 0; // tokenization is done
                        }


"+"                     {
                                token_t *token = token_create(yytext, PLUS);
                                vector_add(tokens, token);
                        }

"-"                     {
                                token_t *token = token_create(yytext, MINUS);
                                vector_add(tokens, token);
                        }

"*"                     {
                                token_t *token = token_create(yytext, MULT);
                                vector_add(tokens, token);
                        }

"/"                     {
                                token_t *token = token_create(yytext, DIV);
                                vector_add(tokens, token);
                        }

"("                     {
                                token_t *token = token_create(yytext, PARENT_OPEN);
                                vector_add(tokens, token);
                        }

")"                     {
                                token_t *token = token_create(yytext, PARENT_CLOSED);
                                vector_add(tokens, token);
                        }

"^"                     {
                                token_t *token = token_create(yytext, POWER);
                                vector_add(tokens, token);
                        }

"sin"                   {
                                token_t *token = token_create(yytext, SIN);
                                vector_add(tokens, token);
                        }

"cos"                   {
                                token_t *token = token_create(yytext, COS);
                                vector_add(tokens, token);
                                
                        }

"tan"                   {
                                token_t *token = token_create(yytext, TAN);
                                vector_add(tokens, token); 
                        }

"!"                     {
                                token_t *token = token_create(yytext, FACTORIAL);
                                vector_add(tokens, token);
                        }

(PI|pi)                 {
                                token_t *token = token_create("3.14159", NUMBER);
                                vector_add(tokens, token);
                        }

(E|e)                   {
                                token_t *token = token_create("1.71828", NUMBER);
                                vector_add(tokens, token);
                        }

[0-9]+(\.[0-9]+)?       {
                                token_t *token = token_create(yytext, NUMBER);
                                vector_add(tokens, token);
                        }

[a-zA-Z_][a-zA-Z0-9_]*  {
                                token_t *token = token_create(yytext, IDENTIFIER);
                                vector_add(tokens, token);
                        }

.                       {
                                token_t *token = token_create(yytext, YYUNDEF);
                                vector_add(tokens, token);
                        }


%%

int flex_wrap() { return 1; }
