%{
#include "calc.tab.h"
%}

%%

[0-9]+(\.[0-9]+)?   { yylval.dval = atof(yytext); return DIGIT; }
[ \t]               { ; }
\n                  { return '\n'; }
"+"                 { return '+'; }
"-"                 { return '-'; }
"*"                 { return '*'; }
"/"                 { return '/'; }
"^"                 { return '^'; }
"("                 { return '('; }
")"                 { return ')'; }
.                   { return yytext[0]; }

%%

int yywrap(){ return 1; }