%{
#include "y.tab.h"
%}

%%

i        { return I; }
t        { return T; }
e        { return E_TOK; }
a        { return A; }
b        { return B; }
[ \t]    { ; }
\n       { }
.        { return yytext[0]; }

%%

int yywrap(){ return 1; }