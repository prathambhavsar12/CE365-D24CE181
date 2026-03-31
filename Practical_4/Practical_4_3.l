%option noyywrap
%{
	#include<stdio.h>
	int ch = 0;
	int word = 0;
	int line = 0;
%}

%%
\n		{ line++; ch++; }
[ \t]+		{ ch += yyleng; }
[^ \t\n]+	{ word++; ch += yyleng; }

%%

int main()
{
	FILE *fp;
	fp = fopen("input.txt","r");
	if(fp == NULL)
	{
	    printf("File not found\n");
	    return 1;
	}
	yyin = fp;
	yylex();

	printf("Character : %d\n", ch);
	printf("Words : %d\n", word);
	printf("Lines : %d\n", line);

	fclose(fp);
	getchar();
	return 0;
}