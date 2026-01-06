%code requires {
    struct Node;
}

%{
#include <cstdio>
#include <cstdlib>

struct Node;

extern int yylex();
void yyerror(const char *s);

extern struct Node* root;

struct Node* make_number(int);
struct Node* make_var(char*);
struct Node* make_binop(char, struct Node*, struct Node*);
struct Node* make_assign(char*, struct Node*);
struct Node* make_decl(char*);
struct Node* make_seq(struct Node*, struct Node*);
struct Node* make_if(char*, int, struct Node*);
%}




%union {
    int ival;
    char* sval;
    Node* node;
}


%token <sval> IDENT
%token <ival> NUMBER

%token INT IF
%token ASSIGN PLUS MINUS EQ
%token LPAREN RPAREN LBRACE RBRACE SEMI


%type <node> program stmt stmt_list expr if_stmt

%%
program:
    stmt_list               { root = $1; }
;

stmt_list:
    stmt_list stmt          { $$ = make_seq($1, $2); }
  | stmt                    { $$ = $1; }
;

stmt:
    INT IDENT SEMI           { $$ = make_decl($2); }
  | IDENT ASSIGN expr SEMI  { $$ = make_assign($1, $3); }
  | if_stmt                 { $$ = $1; }
;

if_stmt:
    IF LPAREN IDENT EQ NUMBER RPAREN LBRACE stmt_list RBRACE
    {
        $$ = make_if($3, $5, $8);
    }
;

expr:
    NUMBER                  { $$ = make_number($1); }
  | IDENT                   { $$ = make_var($1); }
  | expr PLUS expr          { $$ = make_binop('+', $1, $3); }
  | expr MINUS expr         { $$ = make_binop('-', $1, $3); }
;
%%
