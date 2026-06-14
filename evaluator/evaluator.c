#include <stdlib.h>
#include "../headers/evaluator.h"

typedef float (*callback_operate) (ast_node_t *node);

float evaluate_left(ast_node_t *node) {
        return evaluate(ast_node_get_left(node));
}

float evaluate_right(ast_node_t *node) {
        return evaluate(ast_node_get_right(node));
}

float add(ast_node_t *node) {
        return evaluate_left(node) + evaluate_right(node);        
}

float subtract(ast_node_t *node) {
        return evaluate_left(node) - evaluate_right(node);
}

float multiply(ast_node_t *node) {
        return evaluate_left(node) * evaluate_right(node);
}

float divide(ast_node_t *node) {
        return evaluate_left(node) / evaluate_right(node);
}

float unary_plus(ast_node_t *node) {
        return evaluate_left(node);
}

float unary_minus(ast_node_t *node) {
        return -evaluate_left(node);
}

callback_operate get_operator(ast_node_t *node) {
        const char *data = ast_node_get_data(node);

        if (*data == '+') return ast_node_get_right(node) ? add : unary_plus;
        if (*data == '-') return ast_node_get_right(node) ? subtract : unary_minus;
        if (*data == '*') return multiply;
        if (*data == '/') return divide;

        return NULL;
}

float evaluate(ast_node_t *head) {
        if (ast_node_get_type(head) == NUMBER) {
                return strtof(ast_node_get_data(head), NULL);
        } else {
                callback_operate operate = get_operator(head);
                return operate(head);
        }
}