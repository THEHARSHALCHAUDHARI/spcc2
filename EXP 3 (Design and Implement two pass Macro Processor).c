



















































#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX 100

/* ----- TABLE STRUCTURES ----- */

struct MNT {
    char name[20];
    int mdt_index;
    int arg_count;
} mnt[10];

struct MDT {
    char line[80];
} mdt[100];

struct ALA {
    char arg[20];
} ala[10];

int mntc = 0, mdtc = 0;

/* ---------- PASS 1 ---------- */
void pass1()
{
    FILE *fp, *inter;
    char word[20], op1[20], op2[20];

    int in_macro = 0;

    fp = fopen("input3.txt","r");
    inter = fopen("intermediate.txt","w");

    if(fp == NULL)
    {
        printf("Error opening input file\n");
        exit(0);
    }

    while(fscanf(fp,"%s",word) != EOF)
    {
        if(strcmp(word,"MACRO") == 0)
        {
            in_macro = 1;

            fscanf(fp,"%s %s %s", mnt[mntc].name, op1, op2);

            mnt[mntc].mdt_index = mdtc;
            mnt[mntc].arg_count = 2;

            strcpy(ala[0].arg, op1);
            strcpy(ala[1].arg, op2);

            mntc++;
        }
        else if(strcmp(word,"MEND") == 0)
        {
            strcpy(mdt[mdtc++].line, "MEND");
            in_macro = 0;
        }
        else if(in_macro)
        {
            fscanf(fp,"%s", op1);

            if(strcmp(op1, ala[0].arg) == 0)
                strcpy(op1, "#0");
            else if(strcmp(op1, ala[1].arg) == 0)
                strcpy(op1, "#1");

            sprintf(mdt[mdtc++].line, "%s %s", word, op1);
        }
        else
        {
            fscanf(fp,"%s %s", op1, op2);
            fprintf(inter,"%s %s %s\n", word, op1, op2);
        }
    }

    fclose(fp);
    fclose(inter);
}

/* ---------- PASS 2 ---------- */
void pass2()
{
    FILE *inter, *out;
    char word[20], op1[20], op2[20];
    int i, ptr;

    inter = fopen("intermediate.txt","r");
    out = fopen("expanded.txt","w");

    while(fscanf(inter,"%s",word) != EOF)
    {
        int found = -1;

        for(i=0;i<mntc;i++)
        {
            if(strcmp(word,mnt[i].name) == 0)
            {
                found = i;
                break;
            }
        }

        if(found != -1)
        {
            fscanf(inter,"%s %s", op1, op2);

            strcpy(ala[0].arg, op1);
            strcpy(ala[1].arg, op2);

            ptr = mnt[found].mdt_index;

            while(strcmp(mdt[ptr].line,"MEND") != 0)
            {
                char mop[20], marg[20];

                sscanf(mdt[ptr].line,"%s %s", mop, marg);

                if(strcmp(marg,"#0") == 0)
                    strcpy(marg, ala[0].arg);
                else if(strcmp(marg,"#1") == 0)
                    strcpy(marg, ala[1].arg);

                fprintf(out,"%s %s\n", mop, marg);

                ptr++;
            }
        }
        else
        {
            fscanf(inter,"%s %s", op1, op2);
            fprintf(out,"%s %s %s\n", word, op1, op2);
        }
    }

    fclose(inter);
    fclose(out);
}

/* ---------- DISPLAY ---------- */
void display()
{
    int i;
    FILE *fp;
    char ch;

    printf("\n--- MNT ---\n");
    printf("Name\tMDT_Index\tArgs\n");
    for(i=0;i<mntc;i++)
        printf("%s\t%d\t\t%d\n", mnt[i].name, mnt[i].mdt_index, mnt[i].arg_count);

    printf("\n--- MDT ---\n");
    for(i=0;i<mdtc;i++)
        printf("%d\t%s\n", i, mdt[i].line);

    printf("\n--- Expanded Code ---\n");

    fp = fopen("expanded.txt","r");
    while((ch = fgetc(fp)) != EOF)
        putchar(ch);
    fclose(fp);
}

/* ---------- MAIN ---------- */
int main()
{
    printf("Two Pass Macro Processor\n");

    pass1();
    pass2();
    display();

    return 0;
}

INPUT3.TXT:

MACRO
INCR X Y
ADD X
ADD Y
MEND
START
INCR A B
END