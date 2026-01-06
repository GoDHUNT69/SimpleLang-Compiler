#include <iostream>
#include <map>
#include <string>
#include "parser.tab.h"

using namespace std;

map<string, int> symbol_table;
int nextAddr = 0x80;

int getAddr(const string& name) {
    if (!symbol_table.count(name))
        symbol_table[name] = nextAddr++;
    return symbol_table[name];
}

int labelId = 0;
string newLabel() {
    return "L" + to_string(labelId++);
}


enum Type {
    NODE_NUMBER,
    NODE_VAR,
    NODE_BINOP,
    NODE_ASSIGN,
    NODE_DECL,
    NODE_SEQ,
    NODE_IF
};

struct Node {
    Type type;
    int value;             
    char op;                
    string name;       
    Node* left;
    Node* right;
    Node* body;
};


Node* make_number(int v) {
    return new Node{ NODE_NUMBER, v, 0, "", nullptr, nullptr, nullptr };
}

Node* make_var(char* n) {
    return new Node{ NODE_VAR, 0, 0, n, nullptr, nullptr, nullptr };
}

Node* make_binop(char op, Node* l, Node* r) {
    return new Node{ NODE_BINOP, 0, op, "", l, r, nullptr };
}

Node* make_assign(char* n, Node* e) {
    return new Node{ NODE_ASSIGN, 0, 0, n, e, nullptr, nullptr };
}

Node* make_decl(char*) {
    return new Node{ NODE_DECL, 0, 0, "", nullptr, nullptr, nullptr };
}

Node* make_seq(Node* a, Node* b) {
    return new Node{ NODE_SEQ, 0, 0, "", a, b, nullptr };
}

Node* make_if(char* var, int val, Node* body) {
    Node* n = new Node{ NODE_IF, val, 0, var, nullptr, nullptr, body };
    return n;
}



void gen(Node* n) {
    if (!n) return;

    switch (n->type) {

    case NODE_DECL:
        break;

    case NODE_NUMBER:
        cout << "ldi A " << n->value << "\n";
        cout << "push A\n";
        break;

    case NODE_VAR: {
        int addr = getAddr(n->name);
        cout << "mov A M " << addr << "\n";
        cout << "push A\n";
        break;
    }

    case NODE_BINOP:
        gen(n->left);
        gen(n->right);
        cout << "pop B\npop A\n";
        if (n->op == '+') cout << "add\n";
        else cout << "sub\n";
        cout << "push A\n";
        break;

    case NODE_ASSIGN: {
        gen(n->left);
        int addr = getAddr(n->name);
        cout << "pop A\n";
        cout << "mov M A " << addr << "\n";
        break;
    }

    case NODE_SEQ:
        gen(n->left);
        gen(n->right);
        break;

    case NODE_IF: {
        string end = newLabel();
        int addr = getAddr(n->name);

        cout << "mov A M " << addr << "\n";
        cout << "ldi B " << n->value << "\n";
        cout << "cmp\n";
        cout << "jnz %" << end << "\n";

        gen(n->body);

        cout << end << ":\n";
        break;
    }
    }
}


Node* root = nullptr;

int main() {
    cout << ".text" << endl;
    cout << "start:" << endl;
    
    yyparse();
    gen(root);
    cout << "hlt\n";
    
    cout << ".data" << endl;
    
    for (auto& [name, addr] : symbol_table) {
    std::cout << name << " = 0\n";
}

    return 0;
}

void yyerror(const char* s) {
    cerr << "Parse error\n";
}
