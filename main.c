#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/ast.h"
#include "headers/readline.h"
#include "headers/tokenizer.h"
#include "headers/parser.h"
#include "headers/evaluator.h"

int main() {
        // REPL
        while (1) {
                // Read a line
                char *line = readline(">");
                if (strncmp(line, "exit", 4) == 0) { free(line); break; }
                
                // Tokenize the input
                size_t n_tokens = 0;
                token_t **tokens = tokenize(line, &n_tokens);

                // Create abstract syntax tree
                ast_node_t *ast = parse_expression(tokens, n_tokens, false);            
                // Evaluate expression
                if (ast) printf("%.2f\n", evaluate(ast));

                // Print the result
                for (size_t i = 0; i < n_tokens; i++) token_destroy(tokens[i]);
                free(tokens);
                free(line);
                ast_node_destroy(ast);
        }

        return 0;
}
