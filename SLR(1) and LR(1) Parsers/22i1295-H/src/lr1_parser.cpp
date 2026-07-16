//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>

#include <algorithm>

//File headers
#include "lr1_parser.h"

using namespace std;

//Helper: checks if a symbol is already in a vector
static bool lr1_contains(vector<string> values, string symbol){
    return find(values.begin(), values.end(), symbol) != values.end();
}

//Returns the terminal symbols to display in the LR(1) parsing table
static vector<string> lr1_terminals_for_table(grammar_class grammar){
    vector<string> t = grammar_terminals(grammar);
    if(!lr1_contains(t, "$")){
        t.push_back("$");
    }
    sort(t.begin(), t.end());
    return t;
}

//Returns the non-terminal symbols to display in the LR(1) parsing table (excluding the augmented start)
static vector<string> lr1_non_terminals_for_table(grammar_class grammar){
    vector<string> nt = grammar_non_terminals(grammar);
    vector<string> out;
    string augmented = grammar.get_rules()[0].get_head();
    for(string x: nt){
        if(x != augmented){
            out.push_back(x);
        }
    }
    return out;
}

//Builds the canonical LR(1) item sets
vector<vector<lr1_item_class>> lr1_build_items(grammar_class grammar, string &output_text){
    return lr1_canonical_collection(grammar, output_text);
}

//Helper: finds the index of a given LR(1) state in the collection
static int lr1_state_index(vector<vector<lr1_item_class>> states, vector<lr1_item_class> target){
    auto key = [](vector<lr1_item_class> items){
        vector<string> k;
        for(auto &i: items){
            k.push_back(i.item_string());
        }
        sort(k.begin(), k.end());
        return k;
    };

    auto t = key(target);
    for(int i = 0; i < (int)states.size(); i++){
        if(key(states[i]) == t){
            return i;
        }
    }
    return -1;
}

//Builds the LR(1) parsing table from the canonical LR(1) collection
parsing_table_class lr1_parsing_table(grammar_class grammar, vector<vector<lr1_item_class>> states){
    parsing_table_class table;
    string start = grammar.get_rules()[0].get_head();

    for(int i = 0; i < (int)states.size(); i++){
        for(auto item: states[i]){
            string next = item.next_symbol();

            if(next != ""){
                //Shift or goto action
                auto nxt = lr1_goto(states[i], next, grammar);
                int g = lr1_state_index(states, nxt);
                if(g >= 0){
                    if(is_non_terminal_symbol(next)){
                        table.set_goto(i, next, g);
                    }
                    else{
                        table.set_action(i, next, "s" + to_string(g));
                    }
                }
            }
            else{
                //Reduce or accept action; use the item's own lookahead
                if(item.get_head() == start && item.get_lookahead() == "$"){
                    table.set_action(i, "$", "accept");
                }
                else{
                    string prod = item.get_head() + " -> " + join_production(item.get_production());
                    table.set_action(i, item.get_lookahead(), "r" + prod);
                }
            }
        }
    }

    return table;
}

//Runs an LR(1) parse on the given input string
bool lr1_parse_input(grammar_class grammar, parsing_table_class table, string input_string,
                     tree_class &parse_tree, error_handler_class &error_handler, string &trace){
    return bottom_up_parse(grammar, table, input_string, parse_tree, error_handler, trace);
}
