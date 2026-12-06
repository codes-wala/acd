#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Keywords recognized by this small teaching example. */
const char *keywords[] = {
    "int", "float", "char", "if", "else", "while", "for", "return", "void"
};

int isKeyword(const char str[])
{
    int i;
    for (i = 0; i < 9; i++) {
        if (strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int main(void)
{
    char input[100], token[100];
    int i = 0, j;

    printf("Enter a source statement:\n");
    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    /* Reject an overlong line instead of silently analyzing only its prefix. */
    if (strchr(input, '\n') == NULL) {
        int next = getchar();
        if (next != '\n' && next != EOF) {
            fprintf(stderr, "Input too long. Enter at most 99 characters.\n");
            return 1;
        }
    }

    while (input[i] != '\0') {
        if (isalpha((unsigned char)input[i])) {
            j = 0;
            while (isalnum((unsigned char)input[i])) {
                token[j++] = input[i++];
            }
            token[j] = '\0';

            if (isKeyword(token))
                printf("%s\t:\tKeyword\n", token);
            else
                printf("%s\t:\tIdentifier\n", token);
        }
        else if (isdigit((unsigned char)input[i])) {
            j = 0;
            while (isdigit((unsigned char)input[i])) {
                token[j++] = input[i++];
            }
            token[j] = '\0';
            printf("%s\t:\tLiteral\n", token);
        }
        else if (strchr("+-*/=%<>!", input[i])) {
            printf("%c\t:\tOperator\n", input[i]);
            i++;
        }
        else if (strchr("(){}[],;", input[i])) {
            printf("%c\t:\tSpecial Symbol\n", input[i]);
            i++;
        }
        else {
            /* Skip whitespace and other unrecognized characters. */
            i++;
        }
    }
    return 0;
}
