



















































#include<stdio.h>
#include<conio.h>
#include<string.h>
#include<stdlib.h>

int main()
{
    FILE *fp1, *fp2, *fp3, *fp4;

    char label[20], opcode[20], operand[20];
    char sym[20], op[20];
    int addr, symaddr;
    char machinecode[20];

    clrscr();

    fp1 = fopen("OUT2.DAT","r");      // Intermediate file
    fp2 = fopen("SYMTAB2.DAT","r");   // Symbol table
    fp3 = fopen("OPTAB2.DAT","r");    // Opcode table
    fp4 = fopen("OBJCODE2.DAT","w");  // Output object code

    if(fp1 == NULL || fp2 == NULL || fp3 == NULL)
    {
        printf("File error");
        getch();
        return 0;
    }

    printf("\nPASS 2 OUTPUT:\n");
    printf("ADDRESS\tLABEL\tOPCODE\tOPERAND\tOBJECT CODE\n");

    while(fscanf(fp1,"%d %s %s %s",&addr,label,opcode,operand) != EOF)
    {
        strcpy(machinecode,"");

        rewind(fp3);

        while(fscanf(fp3,"%s %s",op,machinecode) != EOF)
        {
            if(strcmp(opcode,op)==0)
            {
                rewind(fp2);
                while(fscanf(fp2,"%s %d",sym,&symaddr) != EOF)
                {
                    if(strcmp(operand,sym)==0)
                    {
                        char temp[10];
                        sprintf(temp,"%d",symaddr);
                        strcat(machinecode,temp);
                        break;
                    }
                }
                break;
            }
        }

        printf("%d\t%s\t%s\t%s\t%s\n",addr,label,opcode,operand,machinecode);
        fprintf(fp4,"%d\t%s\n",addr,machinecode);
    }

    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);

    getch();
    return 0;
}

OUT2.DAT:

2000 ** LDA FIVE
2003 ** STA ALPHA
2006 ** LDCH CHARZ
2009 ** STCH C1
2012 ALPHA RESW 1
2015 FIVE WORD 5
2018 CHARZ BYTE C'Z'
2019 C1 RESB 1

SYMTAB2.DAT:

ALPHA 2012
FIVE 2015
CHARZ 2018
C1 2019

OPTAB2.DAT:

LDA 00
STA 23
LDCH 50
STCH 54