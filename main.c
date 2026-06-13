#include <stdio.h>
#include <string.h>
#include "headers/readline.h"

int main(int argc, char *argv[]) {
        // REPL
        while (1) {
                printf("> ");
                
                // Read a line
                const char *line = readline(">");
                
                printf("You entered: %s\n", line);

                if (strncmp(line, "exit", 4) == 0) break;
                // Tokenize the input
                
                // Create abstract syntax tree
                
                // Evaluate expression

                // Print the result
        }

        return 0;
}
