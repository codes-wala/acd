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

/* Value-numbered DAG for three straight-line binary assignments. */
typedef struct { char leaf, op; int left, right; } Node;
Node nodes[12];
int count = 0;
int current[256];

int operand(unsigned char c)
{
    if (current[c] < 0) {
        current[c] = count;
        nodes[count++] = (Node){(char)c, 0, -1, -1};
    }
    return current[c];
}

int operation(char op, int left, int right)
{
    for (int i = 0; i < count; ++i)
        if (nodes[i].op == op && nodes[i].left == left &&
            nodes[i].right == right) return i;
    nodes[count] = (Node){0, op, left, right};
    return count++;
}

int main(void)
{
    char expr[3][6];
    int reused = 0;
    for (int i = 0; i < 256; ++i) current[i] = -1;
    for (int i = 0; i < 3; ++i) {
        if (!readExpression(expr[i], i + 1)) {
            puts("Invalid expression. Use a=b+c format, without a semicolon.");
            return 1;
        }
    }
    puts("\nOriginal Code:");
    for (int i = 0; i < 3; ++i) puts(expr[i]);
    puts("\nOptimized Intermediate Code:");
    for (int i = 0; i < 3; ++i) {
        char *s = expr[i];
        int left = operand((unsigned char)s[2]);
        int right = operand((unsigned char)s[4]);
        int oldCount = count;
        int result = operation(s[3], left, right);
        if (result == oldCount)
            printf("t%d = %c %c %c\n", result + 1, s[2], s[3], s[4]);
        else
            ++reused;
        printf("%c = t%d\n", s[0], result + 1);
        current[(unsigned char)s[0]] = result;
    }
    printf("\nDAG nodes (edges point to operand nodes):\n");
    for (int i = 0; i < count; ++i) {
        Node n = nodes[i];
        if (!n.op) printf("N%d: %c (initial value or constant)\n", i + 1, n.leaf);
        else printf("N%d: %c -> N%d, N%d\n", i + 1, n.op, n.left + 1, n.right + 1);
    }
    puts("\nFinal variable labels:");
    for (int i = 0; i < 256; ++i)
        if (current[i] >= 0 && isalpha(i))
            printf("%c -> N%d\n", i, current[i] + 1);
    printf("\nRedundant arithmetic operations eliminated: %d\n", reused);
    return 0;
}
