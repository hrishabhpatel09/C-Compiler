%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
void printToken(const char* type, const char* text);
FILE* fp;
%}

%option noyywrap

%%
"//".*                                     { /* Single-line comment - ignore */ }
"/*"([^*]|\*+[^*/])*\*+\/                  { /* Multi-line comment - ignore */ }

"auto"|"break"|"case"|"char"|"const"|"continue"|"default"|"do"|"double"|"else"|"enum"|"extern"|"float"|"for"|"goto"|"if"|"inline"|"int"|"long"|"register"|"restrict"|"return"|"short"|"signed"|"sizeof"|"static"|"struct"|"switch"|"typedef"|"union"|"unsigned"|"void"|"volatile"|"while"|"class"|"namespace"|"new"|"delete"|"this"|"public"|"private"|"protected"|"template"|"typename"|"try"|"catch"|"throw"|"using"|"virtual"|"override" {
    printToken("keyword", yytext);
}

"=="|"!="|"<="|">="|"&&"|"||"|"++"|"--"    { printToken("operator", yytext); }
"="|"+"|"-"|"*"|"/"|"%"|"<"|">"|"!"|"&"|"|"|"^"|"~" { printToken("operator", yytext); }

[0-9]+\.[0-9]+                             { printToken("float literal", yytext); }
[0-9]+                                     { printToken("integer literal", yytext); }

[a-zA-Z_][a-zA-Z0-9_]*                     { printToken("identifier", yytext); }

"\""([^\\\"]|\\.)*"\""                     { printToken("string literal", yytext); }
"\'"([^\\\']|\\.)"\'"                      { printToken("char literal", yytext); }

[\(\){}\[\];:,\.]                          { printToken("delimiter", yytext); }

[\t\r\n ]+                                 { /* skip whitespace */ }

.                                          { printToken("unknown", yytext); }
%%

void printToken(const char* type, const char* text) {
    fprintf(fp, "%-20s : %s\n", type, text);
}

int main(int argc, char **argv) {
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Could not open output.txt for writing.\n");
        return 1;
    }
    printf("Enter C++ code (Ctrl+D to end input):\n");
    fprintf(fp, "Token Type            : Token Text\n");
    yylex();
    fclose(fp);
    return 0;
}