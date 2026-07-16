#ifndef PARSING_TABLE_H
#define PARSING_TABLE_H

//Libraries
#include <string>
#include <vector>
#include <map>

//File headers
#include "items.h"
#include "stack.h"
#include "tree.h"
#include "error_handler.h"

using namespace std;

//Parsing table class used to store ACTION and GOTO entries for bottom-up parsing
class parsing_table_class{
    map<int, map<string, string>> action;
    map<int, map<string, int>> go_to;
    vector<string> conflicts;

    public:
        //Setters
        void set_action(int state, string symbol, string value){
            string &cell = action[state][symbol];
            if(cell != "" && cell != value){
                conflicts.push_back("ACTION[" + to_string(state) + ", " + symbol + "] conflict: " + cell + " / " + value);
            }
            else{
                cell = value;
            }
        }

        void set_goto(int state, string symbol, int value){
            go_to[state][symbol] = value;
        }

        //Getters
        string get_action(int state, string symbol){
            if(action.find(state) == action.end()){
                return "";
            }
            if(action[state].find(symbol) == action[state].end()){
                return "";
            }
            return action[state][symbol];
        }

        int get_goto(int state, string symbol){
            if(go_to.find(state) == go_to.end()){
                return -1;
            }
            if(go_to[state].find(symbol) == go_to[state].end()){
                return -1;
            }
            return go_to[state][symbol];
        }

        vector<string> get_conflicts(){
            return conflicts;
        }

        //Printing
        string table_to_string(vector<string> terminals, vector<string> non_terminals){
            string out = "STATE\t";
            for(string t: terminals){
                out += t + "\t";
            }
            for(string nt: non_terminals){
                out += nt + "\t";
            }
            out += "\n";

            //Determine the highest state index
            int max_state = 0;
            for(auto &e: action){
                if(e.first > max_state){
                    max_state = e.first;
                }
            }
            for(auto &e: go_to){
                if(e.first > max_state){
                    max_state = e.first;
                }
            }

            //Print one row per state
            for(int s = 0; s <= max_state; s++){
                out += to_string(s) + "\t";

                for(string t: terminals){
                    string a = get_action(s, t);
                    out += (a == "" ? "-" : a);
                    out += "\t";
                }
                for(string nt: non_terminals){
                    if(go_to.find(s) != go_to.end() && go_to[s].find(nt) != go_to[s].end()){
                        out += to_string(go_to[s][nt]);
                    }
                    else{
                        out += "-";
                    }
                    out += "\t";
                }
                out += "\n";
            }

            //Append any conflicts found during table construction
            if(!conflicts.empty()){
                out += "\nConflicts:\n";
                for(string c: conflicts){
                    out += c + "\n";
                }
            }

            return out;
        }
};

//Splits an input string into a list of tokens
vector<string> input_split(string input);

//Runs a bottom-up parse on the given input string using the provided table
bool bottom_up_parse(grammar_class grammar, parsing_table_class table, string input_string,
                     tree_class &parse_tree, error_handler_class &error_handler, string &trace);

#endif
