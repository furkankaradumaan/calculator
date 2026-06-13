#include <stdio.h>
#include "../headers/mystring.h"

const char *readline(const char *prompt) {
        string_t *string = string_create(1);
        char ch;
        
        printf("%s ", prompt);
        do {
                ch = getchar();
                if (ch != '\n') {
                        bool added = string_add_character(string, ch);
                        if (!added) {
                                string_destroy(string);
                                return NULL;
                        }
                }
        } while (ch != '\n');

        const char *data = string_get_data(string);
        string_destroy_out(string);

        return data;
}
