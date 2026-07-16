// ast.h
#pragma once
#include <string>
#include <vector>

// The 6 types a JSON value can be
enum class NodeType {
    OBJECT,   // { "key": value, ... }
    ARRAY,    // [ value, value, ... ]
    STR,      // "hello"
    NUM,      // 42 or 3.14
    BOOL,     // true or false
    NUL       // null  (can't name it NULL — that's reserved in C/C++)
};

// One node in the AST tree
struct ASTNode {
    NodeType type;
    std::string value;   // used by STRING, NUMBER, BOOL to store the text

    // OBJECT stores a list of (key, child-node) pairs
    std::vector<std::pair<std::string, ASTNode*>> pairs;

    // ARRAY stores a list of child nodes
    std::vector<ASTNode*> children;

    // Constructor — set the type and optionally a text value
    ASTNode(NodeType t, std::string v = "") : type(t), value(v) {}

    // Destructor — automatically deletes all children when this node is deleted
    // This means calling  delete root_node  cleans up the ENTIRE tree
    ~ASTNode() {
        for (auto& kv : pairs)       delete kv.second;
        for (auto* child : children) delete child;
    }
};
