#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Internal symbols: E = E, R = E', T = T, i = id, $ = end. */
enum { E, R, T, ID, PLUS, END, INVALID };
static const char *names[] = {"E", "E'", "T", "id", "+", "$"};

/* The grammar is fixed; FIRST/FOLLOW and the parsing table are
   constructed by hand. A zero table entry means a syntax error. */
static const int table[3][3] = {
    /* id, +, $ */
    { 1, 0, 0 },  /* E  */
    { 0, 2, 3 },  /* E' */
    { 4, 0, 0 }   /* T  */
};

static int lookahead(const char **p)
{
    while (isspace((unsigned char)**p)) ++*p;
    if (**p == '\0') return END;
    if (**p == '+') return PLUS;
    if ((*p)[0] == 'i' && (*p)[1] == 'd') return ID;
    return INVALID;
}

static int parse(const char *p)
{
    int stack[16] = {END, E};
    int size = 2;
    const char *rules[] = {"Error", "E -> T E'", "E' -> + T E'",
                            "E' -> epsilon", "T -> id"};

    puts("\nParsing steps (stack shown bottom to top):");
    while (size > 0) {
        int top = stack[size - 1];
        int token = lookahead(&p);
        printf("Stack: ");
        for (int i = 0; i < size; ++i) printf("%s ", names[stack[i]]);
        printf("| Lookahead: %s | ", token == INVALID ? "invalid" : names[token]);
        if (token == INVALID) { puts("Error"); return 0; }
        --size;
        if (top >= ID) {
            if (top != token) { puts("Error: terminal mismatch"); return 0; }
            if (top == END) { puts("Accept"); return size == 0; }
            printf("Match %s\n", names[top]);
            p += (top == ID ? 2 : 1);
        } else {
            int rule = table[top][token - ID];
            puts(rules[rule]);
            switch (rule) {
                case 1: stack[size++] = R; stack[size++] = T; break;
                case 2: stack[size++] = R; stack[size++] = T;
                        stack[size++] = PLUS; break;
                case 3: break; /* epsilon: push nothing */
                case 4: stack[size++] = ID; break;
                default: return 0;
            }
        }
    }
    return 0;
}

int main(void)
{
    char input[1024];
    puts("Grammar:\nE -> T E'\nE' -> + T E' | e\nT -> id\n");
    puts("FIRST(E)  = { id }\nFIRST(E') = { +, e }\nFIRST(T)  = { id }\n");
    puts("FOLLOW(E)  = { $ }\nFOLLOW(E') = { $ }\nFOLLOW(T)  = { +, $ }\n");
    puts("LL(1) table:\nNonterminal | id       | +          | $\n"
         "E           | T E'     | Error      | Error\n"
         "E'          | Error    | + T E'     | epsilon\n"
         "T           | id       | Error      | Error\n");
    printf("Enter input string (Example: id+id): ");
    if (!fgets(input, sizeof input, stdin)) {
        puts("String Rejected.");
        return 0;
    }
    if (!strchr(input, '\n') && !feof(stdin)) {
        int c = getchar();
        if (c != '\n' && c != EOF) {
            puts("Input too long. String Rejected.");
            return 0;
        }
    }
    puts(parse(input) ? "String Accepted." : "String Rejected.");
    return 0;
}
