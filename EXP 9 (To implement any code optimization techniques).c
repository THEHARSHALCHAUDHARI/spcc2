



















































#include <stdio.h>
#include <string.h>

char expr[20][50];
int count = 0;

int isDuplicate(char rhs[])
{
    int i;
    for(i = 0; i < count; i++)
    {
        if(strcmp(expr[i], rhs) == 0)
            return 1;
    }
    return 0;
}

int main()
{
    FILE *fp1, *fp2;
    char line[100], rhs[50];
    int i, j;

    fp1 = fopen("input9.txt", "r");
    fp2 = fopen("output9.txt", "w");

    if(fp1 == NULL || fp2 == NULL)
    {
        printf("File Error\n");
        return 0;
    }

    printf("\nOptimized Code:\n\n");

    while(fgets(line, sizeof(line), fp1))
    {
        /* Extract RHS */
        i = 0;
        while(line[i] != '=' && line[i] != '\0')
            i++;

        if(line[i] == '=')
        {
            i++;  // skip '='
            j = 0;

            while(line[i] != '\n' && line[i] != '\0')
            {
                rhs[j++] = line[i++];
            }
            rhs[j] = '\0';

            /* Check duplicate */
            if(!isDuplicate(rhs))
            {
                strcpy(expr[count], rhs);
                count++;

                fprintf(fp2, "%s", line);  // write to file
                printf("%s", line);        // print on screen
            }
        }
        else
        {
            /* For lines like goto */
            fprintf(fp2, "%s", line);
            printf("%s", line);
        }
    }

    fclose(fp1);
    fclose(fp2);

    printf("\n\nOptimization Done.\n");
    return 0;
}

INPUT9.TXT :

t6 = 4 * i
x = a[t6]
t8 = 4 * j
t9 = a[t8]
a[t7] = t9
a[t10] = x
goto B2