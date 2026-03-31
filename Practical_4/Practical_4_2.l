%option noyywrap
%{
	#include<stdio.h>
%}

%%
[cC][hH][aA][rR][uU][sS][aA][tT]	{ printf("university"); }
.|\n	{ printf("%s", yytext); }
%%
int main()
{
	yylex();
	return 0;
}