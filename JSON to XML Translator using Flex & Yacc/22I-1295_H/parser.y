/* parser.y */
%{
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include "ast.h"
#include "xml_gen.h"

extern int  yylex();
extern int  yylineno;
extern int  yycolumn;
void yyerror(const char* msg);

ASTNode* root_node = nullptr;   // stores the finished AST after parsing
%}

/* Enable location tracking for column-based error messages (bonus) */
%locations

/* Tell Bison what types our grammar symbols can carry */
%union {
    char*    str;     /* used by STRING, NUMBER, BOOL_VAL tokens */
    ASTNode* node;    /* used by grammar rules that build AST nodes */
}

/* Declare tokens — these must match what scanner.l returns */
%token LBRACE RBRACE LBRACKET RBRACKET COLON COMMA NULL_VAL
%token <str>  STRING NUMBER BOOL_VAL

/* Declare grammar rule types */
%type <node> value object array pairs_body array_items

%%

/* ── Grammar Rules ── */

/* The top-level rule: a JSON file is exactly one value */
start:
    value    { root_node = $1; }
;

/* A JSON value is one of 6 things */
value:
    object          { $$ = $1; }
  | array           { $$ = $1; }
  | STRING          { $$ = new ASTNode(NodeType::STR, $1); free($1); }
  | NUMBER          { $$ = new ASTNode(NodeType::NUM, $1); free($1); }
  | BOOL_VAL        { $$ = new ASTNode(NodeType::BOOL,   $1); free($1); }
  | NULL_VAL        { $$ = new ASTNode(NodeType::NUL); }
;

/* A JSON object: {} or { key:value, key:value, ... } */
object:
    LBRACE RBRACE
        { $$ = new ASTNode(NodeType::OBJECT); }
  | LBRACE pairs_body RBRACE
        { $$ = $2; }
;

/* One or more key-value pairs */
pairs_body:
    /* First pair — create the OBJECT node and add the first pair */
    STRING COLON value
        {
            $$ = new ASTNode(NodeType::OBJECT);
            $$->pairs.push_back({ std::string($1), $3 });
            free($1);
        }
    /* Additional pairs — append to the existing OBJECT node */
  | pairs_body COMMA STRING COLON value
        {
            $1->pairs.push_back({ std::string($3), $5 });
            free($3);
            $$ = $1;
        }
;

/* A JSON array: [] or [ value, value, ... ] */
array:
    LBRACKET RBRACKET
        { $$ = new ASTNode(NodeType::ARRAY); }
  | LBRACKET array_items RBRACKET
        { $$ = $2; }
;

/* One or more array items */
array_items:
    /* First item — create the ARRAY node and add the first child */
    value
        {
            $$ = new ASTNode(NodeType::ARRAY);
            $$->children.push_back($1);
        }
    /* Additional items — append to the existing ARRAY node */
  | array_items COMMA value
        {
            $1->children.push_back($3);
            $$ = $1;
        }
;

%%

void yyerror(const char* msg) {
    std::cerr << "Syntax Error (line " << yylineno
              << ", col " << yycolumn
              << "): unexpected token" << std::endl;
    exit(1);
}

int main(int argc, char* argv[]) {
    // Parse all tokens from stdin
    yyparse();

    if (root_node) {
        print_ast(root_node);

        std::cout << "<root>";
        generate_xml(root_node, 1);
        std::cout << "\n</root>" << std::endl;

        delete root_node;   // destructor cleans up the entire tree automatically
    }
    return 0;
}
