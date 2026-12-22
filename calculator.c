/*
 * CodeAlpha Internship - Task 1 (Basic): Calculator Program
 * File: calculator.c
 * Standard: ISO C11 (portable across GCC, Clang, and MSVC)
 *
 * Operations: Addition (+), Subtraction (-), Multiplication (*), Division (/)
 * Selection:  switch-case statement
 *
 * Complexity Analysis:
 *   Time Complexity:  O(1) per calculation; O(k) for k calculations in one session.
 *   Space Complexity: O(1) auxiliary space (fixed-size stack variables only).
 */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUF_SIZE 64

/* Discard remaining characters on the current input line (O(m), m = extra chars). */
static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard character */
    }
}

/*
 * Read one full line safely into buf and strip the trailing newline.
 * Returns:  1 on success, 0 on EOF, -1 if input exceeded buffer size.
 */
static int read_line(char *buf, size_t size) {
    char *newline;

    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }

    newline = strchr(buf, '\n');
    if (newline != NULL) {
        *newline = '\0';
        return 1;
    }

    if (feof(stdin)) {
        return 1;
    }

    clear_input_buffer();
    return -1;
}

/*
 * Read a valid finite-range floating-point number (double) from stdin.
 * Rejects empty lines, out-of-range values, and trailing junk like "12abc".
 * Returns: 1 on success, 0 on EOF.
 */
static int read_double(const char *prompt, double *out) {
    char buf[INPUT_BUF_SIZE];

    for (;;) {
        char *start;
        char *end;
        double value;
        int status;

        printf("%s", prompt);
        status = read_line(buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Input too long. Please enter a shorter number.\n");
            continue;
        }

        start = buf;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '\0') {
            printf("Input cannot be empty. Please enter a valid number.\n");
            continue;
        }

        errno = 0;
        value = strtod(start, &end);
        if (end == start) {
            printf("Invalid number. Please try again.\n");
            continue;
        }
        if (errno == ERANGE) {
            printf("Number is out of representable range. Please try again.\n");
            continue;
        }

        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (*end != '\0') {
            printf("Unexpected characters after number. Please try again.\n");
            continue;
        }

        *out = value;
        return 1;
    }
}

/*
 * Read a single non-whitespace character from stdin (rejects multi-char words).
 * Returns: 1 on success, 0 on EOF.
 */
static int read_single_char(const char *prompt, char *out) {
    char buf[INPUT_BUF_SIZE];

    for (;;) {
        char *p;
        char ch;
        int status;

        printf("%s", prompt);
        status = read_line(buf, sizeof(buf));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Input too long. Please enter a single character.\n");
            continue;
        }

        p = buf;
        while (isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            printf("Input cannot be empty. Please enter a single character.\n");
            continue;
        }

        ch = *p++;
        while (isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            printf("Please enter exactly one character.\n");
            continue;
        }

        *out = ch;
        return 1;
    }
}

/*
 * Perform the selected arithmetic operation using switch-case.
 * Returns: 1 on success, 0 on division by zero or invalid operator.
 * Time: O(1) | Space: O(1)
 */
static int calculate(double a, double b, char op, double *result) {
    switch (op) {
        case '+':
            *result = a + b;
            return 1;
        case '-':
            *result = a - b;
            return 1;
        case '*':
            *result = a * b;
            return 1;
        case '/':
            if (b == 0.0) {
                printf("Error: Division by zero is undefined.\n");
                return 0;
            }
            *result = a / b;
            return 1;
        default:
            printf("Error: Invalid operator '%c'. Use +, -, *, or /.\n", op);
            return 0;
    }
}

int main(void) {
    double num1;
    double num2;
    double result;
    char op;
    char choice;

    printf("========================================\n");
    printf("       CodeAlpha - Basic Calculator     \n");
    printf("========================================\n");
    printf("Supported operations: +  -  *  /\n\n");

    do {
        if (!read_double("Enter first number : ", &num1)) {
            break;
        }
        if (!read_single_char("Enter operator (+, -, *, /): ", &op)) {
            break;
        }
        if (!read_double("Enter second number: ", &num2)) {
            break;
        }

        if (calculate(num1, num2, op, &result)) {
            /* Normalize -0.0 to 0.0 for cleaner output. */
            if (result == 0.0) {
                result = 0.0;
            }
            printf("Result: %.10g %c %.10g = %.10g\n\n", num1, op, num2, result);
        } else {
            printf("\n");
        }

        for (;;) {
            if (!read_single_char("Perform another calculation? (y/n): ", &choice)) {
                choice = 'n';
                break;
            }
            choice = (char)tolower((unsigned char)choice);
            if (choice == 'y' || choice == 'n') {
                break;
            }
            printf("Please enter 'y' for yes or 'n' for no.\n");
        }
        printf("\n");
    } while (choice == 'y');

    printf("Thank you for using the calculator. Goodbye!\n");
    return 0;
}
