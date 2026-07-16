//Libraries
#include <iostream>
#include <sstream>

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

        stack_class(string start_symbol){
            initialize(start_symbol);
        }

        //Initializes stack with $ and start symbol
        void initialize(string start_symbol){
            symbols.clear();
            if(start_symbol!=""){
                symbols.push_back("$");
                symbols.push_back(start_symbol);
            }
        }

        //Setters
        void set_symbols(vector<string> symbols){
            this->symbols = symbols;
        }

        //Getters
        vector<string> get_symbols(){
            return symbols;
        }

        string top(){
            if(symbols.size()==0){
                return "";
            }
            return symbols.back();
        }

        bool empty(){
            return symbols.size()==0;
        }

        int size(){
            return symbols.size();
        }

        string stack_string(){
            string output = "";
            for(int i=(int)symbols.size()-1; i>=0; i--){
                output += symbols[i];
                if(i!=0){
                    output += " ";
                }
            }
            return output;
        }

        //Stack operations
        void push(string symbol){
            if(symbol!=""){
                symbols.push_back(symbol);
            }
        }

        void pop(){
            if(symbols.size()>0){
                symbols.pop_back();
            }
        }

        void clear(){
            symbols.clear();
        }
};