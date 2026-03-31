%{
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void yyerror(const char *s);
int yylex();
int valid = 1;
%}

%union {
    double dval;
}

%token <dval> DIGIT
%type  <dval> E T F G L

%left '+' '-'
%left '*' '/'
%right '^'

%%

L:
    E '\n'  { printf("Result = %g\n", $1); valid = 1; }
;

E:
    E '+' T { $$ = $1 + $3; }
  | E '-' T { $$ = $1 - $3; }
  | T       { $$ = $1; }
;

T:
    T '*' F { $$ = $1 * $3; }
  | T '/' F { 
                if($3 == 0){ printf("Invalid expression\n"); exit(0); }
                $$ = $1 / $3; 
             }
  | F       { $$ = $1; }
;

F:
    G '^' F { $$ = pow($1, $3); }
  | G       { $$ = $1; }
;

G:
    '(' E ')'  { $$ = $2; }
  | DIGIT      { $$ = $1; }
;

%%

void yyerror(const char *s) {
    if(valid){
        valid = 0;
        printf("Invalid expression\n");
    }
}

int main() {
    printf("Enter expression: ");
    fflush(stdout);
    yyparse();
    return 0;
}