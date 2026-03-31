%{
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
void yyerror(const char *s);
int yylex();
int valid = 1;
%}

%token I T E_TOK A B

%%

program:
    S
;

S:
    I B T S Sprime
  | A
;

Sprime:
    E_TOK S
  | /* epsilon */
;

%%

void yyerror(const char *s) {
    valid = 0;
}

int main() {
    printf("Enter the string: ");
    yyparse();
    if(valid)
        printf("Valid string\n");
    else
        printf("Invalid string\n");
    return 0;
}
