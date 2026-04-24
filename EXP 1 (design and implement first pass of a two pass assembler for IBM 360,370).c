




















































#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main()
{
    FILE *f1, *f2, *f3;

    int lc = 0, sa = 0, o;
    int found;

    char label[20], opcode[20], operand[50];
    char optab_code[20];

    f1 = fopen("input1.txt", "r");
    f2 = fopen("optab2.txt", "r");
    f3 = fopen("symtab3.txt", "w");

    if(f1 == NULL || f2 == NULL || f3 == NULL)
    {
        printf("Error opening file\n");
        return 0;
    }

    fscanf(f1, "%s %s %s", label, opcode, operand);

    if(strcmp(opcode, "START") == 0)
    {
        sa = atoi(operand);
        lc = sa;
        printf("%d\t%s\t%s\t%s\n", lc, label, opcode, operand);
    }
    else
    {
        lc = 0;
        rewind(f1);
    }

    while(fscanf(f1, "%s %s %s", label, opcode, operand) == 3)
    {
        if(strcmp(opcode, "END") == 0)
            break;

        printf("%d\t%s\t%s\t%s\n", lc, label, opcode, operand);

        if(strcmp(label, "-") != 0)
        {
            fprintf(f3, "%d\t%s\n", lc, label);
        }

        found = 0;

        /* HANDLE DIRECTIVES */
        if(strcmp(opcode, "WORD") == 0)
        {
            lc += 3;
            found = 1;
        }
        else if(strcmp(opcode, "RESW") == 0)
        {
            lc += 3 * atoi(operand);
            found = 1;
        }
        else if(strcmp(opcode, "RESB") == 0)
        {
            lc += atoi(operand);
            found = 1;
        }
        else if(strcmp(opcode, "BYTE") == 0)
        {
            found = 1;

            if(operand[0] == 'C' && operand[1] == '\'')
            {
                int i = 2, count = 0;
                while(operand[i] != '\'' && operand[i] != '\0')
                {
                    count++;
                    i++;
                }
                lc += count;
            }
            else if(operand[0] == 'X' && operand[1] == '\'')
            {
                int len = strlen(operand) - 3;
                lc += len / 2;
            }
        }

        /* CHECK OPTAB ONLY IF NOT DIRECTIVE */
        if(found == 0)
        {
            rewind(f2);

            while(fscanf(f2, "%s %d", optab_code, &o) == 2)
            {
                if(strcmp(opcode, optab_code) == 0)
                {
                    lc += 3;
                    break;
                }
            }
        }
    }

    printf("\nProgram length = %d\n", lc - sa);

    fclose(f1);
    fclose(f2);
    fclose(f3);

    getchar();
    return 0;
}

INPUT1.txt:

COPY START 1000
- LDA ALPHA
- ADD ONE
- SUB TWO
- STA BETA
ALPHA BYTE C'KLNCE'
ONE RESB 2
TWO WORD 5
BETA RESW 1
- END X

OPTAB1.txt:

LDA 00
STA 23
ADD 01
SUB 05