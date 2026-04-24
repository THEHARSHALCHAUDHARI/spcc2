



















































%{
#include <stdio.h>
%}
%%
"int" { printf("Keyword: %s\n", yytext); }
"=" { printf("Operator: %s\n", yytext); }
"+" { printf("Operator: %s\n", yytext); }
";" { printf("Symbol: %s\n", yytext); }
[a-zA-Z_][a-zA-Z0-9_]* { printf("Identifier: %s\n", yytext); }
[0-9]+ { printf("Number: %s\n", yytext); }
[ \t\n]+ { /* ignore whitespace */ }
. { printf("Invalid token: %s\n", yytext); }
%%
int main() {
printf("Enter a C statement:\n");
yylex();
return 0;
}
int yywrap()
{ return 1;
}