



















































HELLO WORLD (Lex):

%option noyywrap

%{
#include <stdio.h>
%}

%%
.|\n    ;
%%

int main()
{
    printf("HELLO WORLD\n");
    yylex();
    return 0;
}

SUM OF TWO NUMBERS:

%option noyywrap

%{
#include <stdio.h>
%}

%%
.|\n    ;
%%
EVEN / ODD PROGRAM
int main()
{
    int a = 2, b = 4;
    int sum = a + b;

    printf("The Sum is %d\n", sum);

    yylex();   // call the scanner
    return 0;
}

EVEN / ODD PROGRAM:

%option noyywrap

%{
#include <stdio.h>
%}

%%
.|\n    ;
%%

int main()
{
    int a;

    printf("Enter Number: ");
    scanf("%d", &a);

    if (a % 2 == 0)
    {
        printf("Number is Even\n");
    }
    else
    {
        printf("Number is Odd\n");
    }

    yylex();
    return 0;
}

STRING ACCEPT / REJECT (ENDS WITH 'b'):

%{
#include <stdio.h>
%}

%%
[a|b]*b    { printf("Accepted: String ends with b\n"); }
[a|b]*     { printf("Rejected: String does not end with b\n"); }
%%

int main()
{
    printf("ROLL NO: C35\n");
    printf("Enter a string of a's and b's:\n");

    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}