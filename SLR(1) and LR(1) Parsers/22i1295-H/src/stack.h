#ifndef STACK_H
#define STACK_H

//Libraries
#include <string>
#include <vector>

using namespace std;

//Stack class used to store parser symbols
class stack_class{
    vector<string> symbols;

    public:
        //Constructors
        stack_class(){
        }

        //Initializes stack with $ and a given start symbol
        void initialize(string start_symbol){
            symbols.clear();
            symbols.push_back("$");
            symbols.push_back(start_symbol);
        }

        //Getters
        bool empty(){
            return symbols.empty();
        }

        string top(){
            if(symbols.size() == 0){
                return "";
            }
            return symbols.back();
        }

        int size(){
            return symbols.size();
        }

        string stack_string(){
            string out = "";
            for(int i = (int)symbols.size() - 1; i >= 0; i--){
                out += symbols[i];
                if(i != 0){
                    out += " ";
                }
            }
            return out;
        }

        //Stack operations
        void push(string symbol){
            if(symbol != ""){
                symbols.push_back(symbol);
            }
        }

        void pop(){
            if(!symbols.empty()){
                symbols.pop_back();
            }
        }

        void clear(){
            symbols.clear();
        }
};

#endif
