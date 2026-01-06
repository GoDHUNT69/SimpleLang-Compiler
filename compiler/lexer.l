%option noyywrap
%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
%}

%%
"int"        { return INT; }
"if"         { return IF; }

"=="         { return EQ; }
"="          { return ASSIGN; }

"+"          { return PLUS; }
"-"          { return MINUS; }

"{"          { return LBRACE; }
"}"          { return RBRACE; }
"("          { return LPAREN; }
")"          { return RPAREN; }
";"          { return SEMI; }

[0-9]+       { yylval.ival = atoi(yytext); return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]* {
                yylval.sval = strdup(yytext);
                return IDENT;
             }

[ \t\n]+     ;   

.            { return yytext[0]; }
%%
