%{
#include<stdio.h>
#include<string.h>

int line=1;
char sym[100][50];
int c=0;
void add(char *s){
    int i;
    for(i=0;i<c;i++){
        if(strcmp(sym[i],s)==0){
            return;
	}
    }
    strcpy(sym[c++],s);
}
%}

%option noyywrap

l   [a-zA-Z_]
d   [0-9]
id  {l}({l}|{d})*
num {d}+(\.{d}+)?
str \"[^\"]*\"
ch  \'[^\']\'

kw  int|char|float|double|return|void|if|else|for|while|do|break|continue|long|struct

%%

"//".* ;

"/*"([^*]|\n|\*+[^*/])*\*+"/" ;

\n              { line++; }

[ \t\r]+        ;

{kw}            { printf("Keyword: %s\n",yytext); }

main            ;

{d}+{l}+        { printf("LEXICAL ERRORS\nLine %d: %s\n",line,yytext); }

{id}            { 
                    printf("Identifier: %s\n",yytext); 
                    add(yytext); 
                }

{num}           { printf("Constant: %s\n",yytext); }

{ch}            { printf("Constant: %s\n",yytext); }

{str}           { printf("String: %s\n",yytext); }

"=="|"!="|"<="|">="|"+"|"-"|"*"|"/"|"="|"<"|">" { printf("Operator: %s\n",yytext); }

"("|")"|"{"|"}"|","|";" { printf("Punctuation: %s\n",yytext); }

.               { printf("LEXICAL ERROR Line %d: %s\n",line,yytext); }

%%

int main(int argc,char *argv[]){
    FILE *fp;
    int i;
    if(argc<2){
        printf("Usage: lexer file.c\n");
        return 0;
    }
    fp=fopen(argv[1],"r");
    if(fp==NULL){
        printf("File not found\n");
        return 0;
    }
    yyin=fp;
    printf("TOKENS\n");
    yylex();
    printf("\nSYMBOL TABLE\n");
    for(i=0;i<c;i++){
        printf("%d) %s\n",i+1,sym[i]);
    }
    fclose(fp);
    return 0;
}