// xml_gen.h
#pragma once
#include "ast.h"

// Generates XML from the AST and prints to stdout
void generate_xml(ASTNode* node, int depth = 0);

// Prints the AST structure to stdout (bonus feature)
void print_ast(ASTNode* node, int depth = 0);
