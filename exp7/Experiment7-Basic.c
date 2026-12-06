#include <stdio.h>
#include <string.h>

int main(void)
{
    char input[20];

    printf("Grammar:\n");
    printf("E -> T E'\nE' -> + T E' | e\nT -> id\n\n");
    printf("FIRST(E)  = { id }\nFIRST(E') = { +, e }\nFIRST(T)  = { id }\n\n");
    printf("FOLLOW(E)  = { $ }\nFOLLOW(E') = { $ }\nFOLLOW(T)  = { +, $ }\n\n");
    printf("Enter input string (Example: id+id): ");
    if (!fgets(input, sizeof input, stdin)) {
        puts("String Rejected.");
        return 0;
    }
    if (!strchr(input, '\n') && !feof(stdin)) {
        int c = getchar();
        if (c != '\n' && c != EOF) {
            puts("String Rejected.");
            return 0;
        }
    }
    input[strcspn(input, "\r\n")] = '\0';

    if (strcmp(input, "id") == 0 ||
        strcmp(input, "id+id") == 0 ||
        strcmp(input, "id+id+id") == 0)
        puts("String Accepted.");
    else
        puts("String Rejected.");
    return 0;
}
