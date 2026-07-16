//Libraries
#include <iostream>
#include <sstream>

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
        void set_symbol(string symbol){
            this->symbol = symbol;
        }

        void add_child(tree_node_class* child){
            children.push_back(child);
        }

        void add_child(string symbol){
            tree_node_class* child = new tree_node_class(symbol);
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

    string tree_to_string_helper(tree_node_class* node, int depth){
        if(node==NULL){
            return "";
        }

        string output = "";
        for(int i=0; i<depth; i++){
            output += "  ";
        }
        output += node->get_symbol() + "\n";

        vector<tree_node_class*> children = node->get_children();
        for(tree_node_class* child: children){
            output += tree_to_string_helper(child, depth+1);
        }

        return output;
    }

    public:
        //Constructors
        tree_class(){
            root = NULL;
        }

        tree_class(string symbol){
            root = new tree_node_class(symbol);
        }

        //Destructor
        ~tree_class(){
            if(root!=NULL){
                delete root;
            }
        }

        //Setters
        void set_root(string symbol){
            if(root!=NULL){
                delete root;
            }
            root = new tree_node_class(symbol);
        }

        void set_root(tree_node_class* node){
            if(root!=NULL){
                delete root;
            }
            root = node;
        }

        //Getters
        tree_node_class* get_root(){
            return root;
        }

        //Printing
        void print_tree(){
            cout<<to_string();
        }

        string to_string(){
            return tree_to_string_helper(root, 0);
        }
};