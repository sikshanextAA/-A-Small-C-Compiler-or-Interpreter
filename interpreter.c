#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Global pointer to the expression string
const char *p;

// Function prototypes for our recursive parser
int parse_expression();
int parse_term();
int parse_factor();

void skip_whitespace() {
    while (isspace(*p)) {
        p++;
    }
}

// Parses a number or a parenthesized expression
int parse_factor() {
    skip_whitespace();
    if (*p == '(') {
        p++; // Consume '('
        int result = parse_expression();
        skip_whitespace();
        if (*p == ')') {
            p++; // Consume ')'
            return result;
        } else {
            fprintf(stderr, "Error: Mismatched parentheses\n");
            exit(1);
        }
    } else if (isdigit(*p)) {
        return strtol(p, (char **)&p, 10);
    } else {
        fprintf(stderr, "Error: Unexpected character '%c'\n", *p);
        exit(1);
    }
}

// Parses multiplication and division
int parse_term() {
    int result = parse_factor();
    skip_whitespace();
    while (*p == '*' || *p == '/') {
        char op = *p;
        p++;
        int rhs = parse_factor();
        if (op == '*') {
            result *= rhs;
        } else {
            if (rhs == 0) {
                fprintf(stderr, "Error: Division by zero\n");
                exit(1);
            }
            result /= rhs;
        }
        skip_whitespace();
    }
    return result;
}

// Parses addition and subtraction
int parse_expression() {
    int result = parse_term();
    skip_whitespace();
    while (*p == '+' || *p == '-') {
        char op = *p;
        p++;
        int rhs = parse_term();
        if (op == '+') {
            result += rhs;
        } else {
            result -= rhs;
        }
        skip_whitespace();
    }
    return result;
}

int main() {
    char expression[256];
    printf("--- Simple C Expression Interpreter ---\n");
    printf("Enter an expression to evaluate (e.g., 10 * (2 + 3)):\n> ");

    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        return 1;
    }

    p = expression; // Set the global pointer to the start of the string
    int result = parse_expression();

    skip_whitespace();
    if (*p != '\0' && *p != '\n') {
        fprintf(stderr, "Error: Invalid characters at end of expression: %s\n", p);
        return 1;
    }

    printf("Result: %d\n", result);

    return 0;
}