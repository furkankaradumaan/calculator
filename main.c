#include <stdio.h>
#include <string.h>
#include "headers/readline.h"

int main() {
        // REPL
        while (1) {
                // Read a line
                const char *line = readline(">");

                if (strncmp(line, "exit", 4) == 0) break;
                // Tokenize the input
                
                // Create abstract syntax tree
                
                // Evaluate expression

                // Print the result
        }

        return 0;
}
