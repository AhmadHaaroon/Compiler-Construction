#ifndef TREE_H
#define TREE_H

//Libraries
#include <string>
#include <vector>

using namespace std;

//Tree node class used to store parse tree nodes
class tree_node_class{
    string symbol;
    vector<tree_node_class*> children;

    public:
        //Constructors
        tree_node_class(string symbol="@"){
            this->symbol = symbol;
        }

        //Destructor
        ~tree_node_class(){
            for(tree_node_class* child: children){
                delete child;
            }
            children.clear();
        }

        //Setters
        void add_child(tree_node_class* child){
            children.push_back(child);
        }

        //Getters
        string get_symbol(){
            return symbol;
        }

        vector<tree_node_class*> get_children(){
            return children;
        }
};

//Parse tree class used to keep track of the full tree
class tree_class{
    tree_node_class* root;

    string helper(tree_node_class* node, int depth){
        if(node == NULL){
            return "";
        }

        string out = "";
        for(int i = 0; i < depth; i++){
            out += "  ";
        }
        out += node->get_symbol() + "\n";

        for(auto child: node->get_children()){
            out += helper(child, depth + 1);
        }

        return out;
    }

    public:
        //Constructors
        tree_class(){
            root = NULL;
        }

        //Destructor
        ~tree_class(){
            if(root != NULL){
                delete root;
            }
        }

        //Setters
        void set_root(tree_node_class* node){
            if(root != NULL){
                delete root;
            }
            root = node;
        }

        void set_root(string symbol){
            if(root != NULL){
                delete root;
            }
            root = new tree_node_class(symbol);
        }

        //Getters
        tree_node_class* get_root(){
            return root;
        }

        //Printing
        string to_string(){
            return helper(root, 0);
        }
};

#endif
