//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>

#include <algorithm>

//File headers
#include "first_follow.h"

using namespace std;

//Helper: checks if a value is already in a vector
static bool ff_contains(vector<string> values, string symbol){
    return find(values.begin(), values.end(), symbol) != values.end();
}

//Helper: adds a symbol to a vector only if it is not already present
static void ff_add_unique(vector<string> &values, string symbol){
    if(!ff_contains(values, symbol)){
        values.push_back(symbol);
    }
}

//Computes the First set of a sequence of symbols
vector<string> first_of_sequence(vector<string> symbols, map<string, vector<string>> first_set){
    vector<string> out;

    if(symbols.empty()){
        ff_add_unique(out, "@");
        return out;
    }

    bool all_nullable = true;
    for(string symbol: symbols){
        //If the symbol itself is epsilon, the sequence is nullable
        if(is_epsilon_symbol(symbol)){
            ff_add_unique(out, "@");
            all_nullable = true;
            break;
        }
        //If the symbol is a terminal, add it and stop
        if(!is_non_terminal_symbol(symbol)){
            ff_add_unique(out, symbol);
            all_nullable = false;
            break;
        }
        //If the symbol is a non-terminal, add its First set (minus epsilon)
        if(first_set.find(symbol) == first_set.end()){
            first_set[symbol] = {};
        }

        bool nullable = false;
        for(string f: first_set[symbol]){
            if(f == "@"){
                nullable = true;
            }
            else{
                ff_add_unique(out, f);
            }
        }
        //If the non-terminal cannot derive epsilon, stop propagating
        if(!nullable){
            all_nullable = false;
            break;
        }
    }

    if(all_nullable){
        ff_add_unique(out, "@");
    }
    return out;
}

//First and Follow set computation function
grammar_class first_follow_computation(grammar_class grammar){
    vector<rule_class> rules = grammar.get_rules();

    //Declaring first and follow sets
    map<string, vector<string>> first_set, follow_set;
    for(auto &r: rules){
        first_set[r.get_head()] = {};
        follow_set[r.get_head()] = {};
    }

    if(rules.empty()){
        return grammar;
    }

    //Computing first sets using a fixed-point iteration
    bool changed = true;
    while(changed){
        changed = false;

        for(auto &r: rules){
            string A = r.get_head();

            for(string prod: r.get_productions()){
                vector<string> syms = split_production(prod);

                //If the production is epsilon, add epsilon to First(A)
                if(syms.empty() || is_epsilon_symbol(prod)){
                    if(!ff_contains(first_set[A], "@")){
                        first_set[A].push_back("@");
                        changed = true;
                    }
                    continue;
                }

                bool all_nullable = true;
                for(string s: syms){
                    if(is_epsilon_symbol(s)){
                        if(!ff_contains(first_set[A], "@")){
                            first_set[A].push_back("@");
                            changed = true;
                        }
                        all_nullable = true;
                        break;
                    }
                    //Terminal: add it and stop
                    if(!is_non_terminal_symbol(s)){
                        if(!ff_contains(first_set[A], s)){
                            first_set[A].push_back(s);
                            changed = true;
                        }
                        all_nullable = false;
                        break;
                    }
                    //Non-terminal: propagate its First set
                    bool nullable = false;
                    for(string f: first_set[s]){
                        if(f == "@"){
                            nullable = true;
                        }
                        else if(!ff_contains(first_set[A], f)){
                            first_set[A].push_back(f);
                            changed = true;
                        }
                    }
                    if(!nullable){
                        all_nullable = false;
                        break;
                    }
                }

                if(all_nullable && !ff_contains(first_set[A], "@")){
                    first_set[A].push_back("@");
                    changed = true;
                }
            }
        }
    }

    //Computing follow sets; add $ to start symbol's follow
    follow_set[rules[0].get_head()].push_back("$");

    changed = true;
    while(changed){
        changed = false;

        for(auto &r: rules){
            string A = r.get_head();

            for(string prod: r.get_productions()){
                vector<string> syms = split_production(prod);

                for(int i = 0; i < (int)syms.size(); i++){
                    string B = syms[i];
                    //Only process non-terminals
                    if(!is_non_terminal_symbol(B)){
                        continue;
                    }

                    //Collect the suffix beta that follows B
                    vector<string> beta;
                    for(int j = i + 1; j < (int)syms.size(); j++){
                        beta.push_back(syms[j]);
                    }

                    vector<string> first_beta = first_of_sequence(beta, first_set);

                    //Add First(beta) - {epsilon} to Follow(B)
                    for(string x: first_beta){
                        if(x != "@" && !ff_contains(follow_set[B], x)){
                            follow_set[B].push_back(x);
                            changed = true;
                        }
                    }

                    //If beta can derive epsilon, add Follow(A) to Follow(B)
                    if(beta.empty() || ff_contains(first_beta, "@")){
                        for(string x: follow_set[A]){
                            if(!ff_contains(follow_set[B], x)){
                                follow_set[B].push_back(x);
                                changed = true;
                            }
                        }
                    }
                }
            }
        }
    }

    //Store computed sets back into the grammar
    grammar.set_first_set(first_set);
    grammar.set_follow_set(follow_set);

    //Print first sets
    cout << "First set:" << endl;
    for(auto &e: first_set){
        cout << ".    " << e.first << " : { ";
        for(int i = 0; i < (int)e.second.size(); i++){
            cout << e.second[i];
            if(i != (int)e.second.size() - 1){
                cout << " , ";
            }
        }
        cout << " }" << endl;
    }

    //Print follow sets
    cout << "Follow set:" << endl;
    for(auto &e: follow_set){
        cout << ".    " << e.first << " : { ";
        for(int i = 0; i < (int)e.second.size(); i++){
            cout << e.second[i];
            if(i != (int)e.second.size() - 1){
                cout << " , ";
            }
        }
        cout << " }" << endl;
    }

    cout << endl;

    return grammar;
}
