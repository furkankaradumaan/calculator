#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/ast.h"
#include "headers/readline.h"
#include "headers/tokenizer.h"
#include "headers/parser.h"

void display(ast_node_t *node, size_t i) {
        if (!node) return;
        
        for (size_t j = 0; j < i; j++) printf("\t");

        if (ast_node_get_type(node) == NUMBER) {
                printf("Number(%s)\n", ast_node_get_data(node));
        } else {
                printf("No(%d)\n", ast_node_get_type(node));
        }

        display(ast_node_get_left(node), i+1);
        display(ast_node_get_right(node), i+1);
}

int main() {
        // REPL
        while (1) {
                // Read a line
                char *line = readline(">");
                if (strncmp(line, "exit", 4) == 0) { free(line); break; }
                
                // Tokenize the input
                size_t n_tokens = 0;
                token_t **tokens = tokenize(strdup(line), &n_tokens);

                // Create abstract syntax tree
                ast_node_t *ast = parse_expression(tokens, n_tokens, false);
                display(ast, 0);                

                // Evaluate expression

                // Print the result
                free(tokens);
                free(line);
        }

        return 0;
}
