#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* A statement has the form a=b+c (single-character operands). */
int readExpression(char expr[6], int number)
{
    char line[128], lhs, left, op, right, extra;
    printf("Enter Expression %d (Example: %s): ", number,
           number == 1 ? "a=b+c" : number == 2 ? "d=b+c" : "e=a*d");
    if (!fgets(line, sizeof line, stdin)) return 0;
    if (!strchr(line, '\n') && !feof(stdin)) return 0;
    if (sscanf(line, " %c = %c %c %c %c", &lhs, &left, &op, &right, &extra) != 4 ||
        !isalpha((unsigned char)lhs) || !isalnum((unsigned char)left) ||
        !isalnum((unsigned char)right) || !strchr("+-*/%", op)) return 0;
    expr[0] = lhs; expr[1] = '='; expr[2] = left;
    expr[3] = op; expr[4] = right; expr[5] = '\0';
    return 1;
}

int main(void)
{
    char expr1[6], expr2[6], expr3[6];
    if (!readExpression(expr1, 1) || !readExpression(expr2, 2) ||
        !readExpression(expr3, 3)) {
        puts("Invalid expression. Use a=b+c format, without a semicolon.");
        return 1;
    }
    printf("\nOriginal Code:\n%s\n%s\n%s\n", expr1, expr2, expr3);

    /* Compare the right-hand sides of the first two assignments. */
    const char *rhs1 = strchr(expr1, '=') + 1;
    const char *rhs2 = strchr(expr2, '=') + 1;

    /* Reuse is unsafe when assignment 1 changes one of its operands. */
    if (strcmp(rhs1, rhs2) == 0 &&
        expr1[0] != rhs1[0] && expr1[0] != rhs1[2]) {
        printf("\nCommon Sub-expression Found: %s\n", rhs1);
        printf("\nOptimized Intermediate Code:\n");
        printf("t1 = %s\n%c = t1\n%c = t1\n%s\n",
               rhs1, expr1[0], expr2[0], expr3);
    } else {
        puts("\nNo Common Sub-expression Found.");
    }
    return 0;
}
