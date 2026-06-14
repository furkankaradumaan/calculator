#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/readline.h"
#include "headers/tokenizer.h"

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
                
                

                // Evaluate expression

                // Print the result
                free(tokens);
                free(line);
        }

        return 0;
}
