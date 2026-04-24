



















































#include<stdio.h>
#include<string.h>
#include<ctype.h>

char production[10][10];
char first[10], follow[10];
int n;

/* -------- ADD WITHOUT DUPLICATE -------- */
void addToSet(char *set, char val)
{
    int i, len;

    for(i = 0; set[i] != '\0'; i++)
    {
        if(set[i] == val)
            return;
    }

    len = strlen(set);
    set[len] = val;
    set[len+1] = '\0';
}

/* -------- FIRST FUNCTION -------- */
void findFirst(char c)
{
    int i;

    if(!isupper(c))
    {
        addToSet(first, c);
        return;
    }

    for(i = 0; i < n; i++)
    {
        if(production[i][0] == c)
        {
            if(production[i][2] == '#')
            {
                addToSet(first, '#');
            }
            else
            {
                findFirst(production[i][2]);
            }
        }
    }
}

/* -------- FOLLOW FUNCTION -------- */
void findFollow(char c)
{
    int i, j, k;
    char tempFirst[10];

    if(production[0][0] == c)
        addToSet(follow, '$');

    for(i = 0; i < n; i++)
    {
        for(j = 2; j < strlen(production[i]); j++)
        {
            if(production[i][j] == c)
            {
                if(production[i][j+1] != '\0')
                {
                    if(!isupper(production[i][j+1]))
                    {
                        addToSet(follow, production[i][j+1]);
                    }
                    else
                    {
                        strcpy(tempFirst, "");
                        strcpy(first, "");
                        findFirst(production[i][j+1]);

                        for(k = 0; first[k] != '\0'; k++)
                        {
                            if(first[k] != '#')
                                addToSet(follow, first[k]);
                        }
                    }
                }
                else if(production[i][0] != c)
                {
                    findFollow(production[i][0]);
                }
            }
        }
    }
}

/* -------- MAIN -------- */
int main()
{
    int i, j, len;
    char done[10];
    char c;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (E=a format):\n");
    for(i = 0; i < n; i++)
    {
        scanf("%s", production[i]);
    }

    strcpy(done, "");

    /* FIRST */
    printf("\nFIRST sets:\n");
    for(i = 0; i < n; i++)
    {
        c = production[i][0];

        if(strchr(done, c))
            continue;

        strcpy(first, "");
        findFirst(c);

        printf("FIRST(%c) = { ", c);
        for(j = 0; first[j] != '\0'; j++)
            printf("%c ", first[j]);
        printf("}\n");

        len = strlen(done);
        done[len] = c;
        done[len+1] = '\0';
    }

    /* FOLLOW */
    strcpy(done, "");
    printf("\nFOLLOW sets:\n");

    for(i = 0; i < n; i++)
    {
        c = production[i][0];

        if(strchr(done, c))
            continue;

        strcpy(follow, "");
        findFollow(c);

        printf("FOLLOW(%c) = { ", c);
        for(j = 0; follow[j] != '\0'; j++)
            printf("%c ", follow[j]);
        printf("}\n");

        len = strlen(done);
        done[len] = c;
        done[len+1] = '\0';
    }

    return 0;
}

PUT THIS IN INPUT:

Enter number of productions: 3

S=aA
A=b
A=# 

OR 

Enter number of productions: 5

E=TX
X=+TX|#
T=FY
Y=*FY|#
F=(E)|i