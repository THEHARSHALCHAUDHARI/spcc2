



















































#include <stdio.h>
#include <string.h>
#include <ctype.h>

char stack[100];
char input[100];
int top = -1;

void push(char x)
{
    top++;
    stack[top] = x;
}

char pop()
{
    return stack[top--];
}

char peek()
{
    return stack[top];
}

/* Parsing Table */
char table[5][6][20] = {
    {"TX", "", "", "TX", "", ""},       /* E */
    {"", "+TX", "", "", "#", "#"},      /* X */
    {"FY", "", "", "FY", "", ""},       /* T */
    {"", "#", "*FY", "", "#", "#"},     /* Y */
    {"i", "", "", "(E)", "", ""}        /* F */
};

/* Row mapping */
int row(char c)
{
    if (c == 'E') return 0;
    if (c == 'X') return 1;
    if (c == 'T') return 2;
    if (c == 'Y') return 3;
    if (c == 'F') return 4;
    return -1;
}

/* Column mapping */
int col(char c)
{
    if (c == 'i') return 0;
    if (c == '+') return 1;
    if (c == '*') return 2;
    if (c == '(') return 3;
    if (c == ')') return 4;
    if (c == '$') return 5;
    return -1;
}

int main()
{
    int i = 0;
    int j;
    char x;
    char m[20];

    printf("\nGrammar Used:\n");
    printf("E -> TX\n");
    printf("X -> +TX | #\n");
    printf("T -> FY\n");
    printf("Y -> *FY | #\n");
    printf("F -> (E) | i\n");

    printf("\nEnter input string (use i for id, end with $): ");
    scanf("%s", input);

    push('$');
    push('E');

    printf("\nStack\tInput\tAction\n");

    while (1)
    {
        x = peek();

        printf("\n");

        /* print stack */
        for (j = top; j >= 0; j--)
        {
            printf("%c", stack[j]);
        }

        printf("\t%s\t", input + i);

        if (x == input[i])
        {
            printf("Match %c", x);
            pop();
            i++;
        }
        else if (x == '#')
        {
            pop();
        }
        else if (isupper(x))
        {
            strcpy(m, table[row(x)][col(input[i])]);

            if (strlen(m) == 0)
            {
                printf("Error");
                break;
            }

            printf("%c->%s", x, m);
            pop();

            if (strcmp(m, "#") != 0)
            {
                for (j = strlen(m) - 1; j >= 0; j--)
                {
                    push(m[j]);
                }
            }
        }
        else
        {
            printf("Error");
            break;
        }

        /* ✅ FINAL ACCEPT CONDITION */
        if (peek() == '$' && input[i] == '$')
        {
            printf("\n\nString Accepted\n");
            return 0;
        }
    }

    printf("\n\nString Rejected\n");
    return 0;
}

GIVE INPUT:

i*i+i$