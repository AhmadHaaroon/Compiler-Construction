// xml_gen.cpp
#include <iostream>
#include <string>
#include "xml_gen.h"

// Replace special XML characters so the output stays valid XML
std::string escape_xml(const std::string& s) {
    std::string result;
    for (char c : s) {
        if      (c == '&') result += "&amp;";
        else if (c == '<') result += "&lt;";
        else if (c == '>') result += "&gt;";
        else               result += c;
    }
    return result;
}

// Recursively generate XML from an AST node
// depth controls indentation for pretty-printing
void generate_xml(ASTNode* node, int depth) {
    if (!node) return;
    std::string pad(depth * 2, ' ');   // 2 spaces per depth level

    switch (node->type) {

        case NodeType::OBJECT:
            // For each key-value pair, print <key>...</key>
            for (auto& kv : node->pairs) {
                // Special case: null value -> self-closing tag <key/>
                if (kv.second->type == NodeType::NUL) {
                    std::cout << "\n" << pad << "<" << kv.first << "/>";
                } else {
                    std::cout << "\n" << pad << "<" << kv.first << ">";
                    generate_xml(kv.second, depth + 1);
                    // If the child is a scalar, close tag on same line
                    NodeType ct = kv.second->type;
                    if (ct == NodeType::STR || ct == NodeType::NUM || ct == NodeType::BOOL) {
                        std::cout << "</" << kv.first << ">";
                    } else {
                        std::cout << "\n" << pad << "</" << kv.first << ">";
                    }
                }
            }
            break;

        case NodeType::ARRAY:
            // Each array element becomes <item>...</item>
            for (ASTNode* child : node->children) {
                std::cout << "\n" << pad << "<item>";
                generate_xml(child, depth + 1);
                NodeType ct = child->type;
                if (ct == NodeType::STR || ct == NodeType::NUM || ct == NodeType::BOOL) {
                    std::cout << "</item>";
                } else {
                    std::cout << "\n" << pad << "</item>";
                }
            }
            break;

        case NodeType::STR:
        case NodeType::NUM:
        case NodeType::BOOL:
            // Scalar values: print the text with XML escaping
            std::cout << escape_xml(node->value);
            break;

        case NodeType::NUL:
            // Nothing to print — the parent OBJECT case already handled it
            break;
    }
}

// Print the AST structure (bonus feature — useful for debugging)
void print_ast(ASTNode* node, int depth) {
    if (!node) return;
    std::string pad(depth * 2, ' ');

    switch (node->type) {
        case NodeType::OBJECT:
            std::cout << pad << "OBJECT\n";
            for (auto& kv : node->pairs) {
                std::cout << pad << "  key: \"" << kv.first << "\"\n";
                print_ast(kv.second, depth + 2);
            }
            break;
        case NodeType::ARRAY:
            std::cout << pad << "ARRAY\n";
            for (auto* child : node->children)
                print_ast(child, depth + 1);
            break;
        case NodeType::STR:
            std::cout << pad << "STRING: \"" << node->value << "\"\n"; break;
        case NodeType::NUM:
            std::cout << pad << "NUMBER: "   << node->value << "\n";  break;
        case NodeType::BOOL:
            std::cout << pad << "BOOL: "     << node->value << "\n";  break;
        case NodeType::NUL:
            std::cout << pad << "NULL\n"; break;
    }
}
