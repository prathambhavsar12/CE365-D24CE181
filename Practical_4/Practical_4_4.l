%option noyywrap
%{
	#include<stdio.h>
	int len = 0;
	int low = 0;
	int up = 0;
	int digit = 0;
	int sym = 0;
%}

%%
[a-z]		{ low = 1; len++; }
[A-Z]		{ up = 1; len++; }
[0-9]		{ digit = 1; len++; }
[\*\;\#\@\$]	{ sym = 1; len++; }
\n		{ return 0; }


%%
int main()
{
	printf("ENter Password : ");
	yylex();

	if(len>=9 && len<=15 && low && up && digit && sym)
	{
		printf("Valid Password\n");
	}
	else
	{
		printf("Invalid Password\n");
	}
	return 0;
}