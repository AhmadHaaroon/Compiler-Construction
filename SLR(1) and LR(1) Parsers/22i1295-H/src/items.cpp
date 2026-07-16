//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>

#include <algorithm>

//File headers
#include "items.h"

using namespace std;

//Helper: checks if a symbol is already in a vector
static bool it_contains(vector<string> values, string symbol){
    return find(values.begin(), values.end(), symbol) != values.end();
}

//Helper: adds a symbol to a vector only if it is not already present
static void it_add_unique(vector<string> &values, string symbol){
    if(!it_contains(values, symbol)){
        values.push_back(symbol);
    }
}

//Helper: checks if an LR(0) item already exists in a set
static bool lr0_item_exists(vector<lr0_item_class> items, lr0_item_class item){
    for(auto current: items){
        if(current.same_item(item)){
            return true;
        }
    }
    return false;
}

//Helper: checks if an LR(1) item already exists in a set
static bool lr1_item_exists(vector<lr1_item_class> items, lr1_item_class item){
    for(auto current: items){
        if(current.same_item(item)){
            return true;
        }
    }
    return false;
}

//Returns a list of all non-terminals in the grammar
vector<string> grammar_non_terminals(grammar_class grammar){
    vector<string> out;
    for(auto rule: grammar.get_rules()){
        it_add_unique(out, rule.get_head());
    }
    return out;
}

//Returns a list of all terminals in the grammar
vector<string> grammar_terminals(grammar_class grammar){
    vector<string> out;
    vector<string> nonterms = grammar_non_terminals(grammar);

    for(auto rule: grammar.get_rules()){
        for(string p: rule.get_productions()){
            for(string sym: split_production(p)){
                if(sym != "@" && !is_non_terminal_symbol(sym) && !it_contains(nonterms, sym)){
                    it_add_unique(out, sym);
                }
            }
        }
    }

    sort(out.begin(), out.end());
    return out;
}

//Returns all grammar symbols (terminals and non-terminals) used for item construction
vector<string> grammar_symbols_for_items(grammar_class grammar){
    vector<string> out = grammar_terminals(grammar);
    for(string nt: grammar_non_terminals(grammar)){
        it_add_unique(out, nt);
    }
    sort(out.begin(), out.end());
    return out;
}

//Computes the LR(0) closure of a set of items
vector<lr0_item_class> lr0_closure(vector<lr0_item_class> items, grammar_class grammar){
    vector<lr0_item_class> closure = items;
    bool changed = true;

    while(changed){
        changed = false;

        for(int i = 0; i < (int)closure.size(); i++){
            auto item = closure[i];
            string sym = item.next_symbol();

            //Only expand non-terminals after the dot
            if(sym == "" || !is_non_terminal_symbol(sym)){
                continue;
            }

            for(auto rule: grammar.get_rules()){
                if(rule.get_head() != sym){
                    continue;
                }
                for(string rhs: rule.get_productions()){
                    vector<string> prod = split_production(rhs);
                    lr0_item_class ni(sym, prod, 0);
                    if(!lr0_item_exists(closure, ni)){
                        closure.push_back(ni);
                        changed = true;
                    }
                }
            }
        }
    }

    sort(closure.begin(), closure.end(), [](lr0_item_class a, lr0_item_class b){
        return a.item_string() < b.item_string();
    });
    return closure;
}

//Computes the LR(0) goto set for a given symbol
vector<lr0_item_class> lr0_goto(vector<lr0_item_class> items, string symbol, grammar_class grammar){
    vector<lr0_item_class> moved;

    for(auto item: items){
        if(item.next_symbol() == symbol){
            auto x = item;
            x.advance_dot();
            moved.push_back(x);
        }
    }

    if(moved.empty()){
        return moved;
    }

    return lr0_closure(moved, grammar);
}

//Helper: builds a sorted key for a set of LR(0) items (used for state deduplication)
static vector<string> key0(vector<lr0_item_class> items){
    vector<string> k;
    for(auto item: items){
        k.push_back(item.item_string());
    }
    sort(k.begin(), k.end());
    return k;
}

//Converts a collection of LR(0) states to a printable string
string lr0_collection_to_string(vector<vector<lr0_item_class>> states){
    string out = "";
    for(int i = 0; i < (int)states.size(); i++){
        out += "I" + to_string(i) + ":\n";
        for(auto item: states[i]){
            out += "    " + item.item_string() + "\n";
        }
        out += "\n";
    }
    return out;
}

//Builds the canonical LR(0) collection of item sets
vector<vector<lr0_item_class>> lr0_canonical_collection(grammar_class grammar, string &output_text){
    vector<vector<lr0_item_class>> states;
    vector<vector<string>> keys;
    queue<int> q;

    vector<rule_class> rules = grammar.get_rules();
    if(rules.empty()){
        output_text = "";
        return states;
    }

    //Construct the initial state from the augmented start rule
    vector<string> start_rhs = split_production(rules[0].get_productions()[0]);
    vector<lr0_item_class> start{ lr0_item_class(rules[0].get_head(), start_rhs, 0) };
    start = lr0_closure(start, grammar);
    states.push_back(start);
    keys.push_back(key0(start));
    q.push(0);

    vector<string> symbols = grammar_symbols_for_items(grammar);

    //Process each state in the queue
    while(!q.empty()){
        int cur = q.front();
        q.pop();

        for(string sym: symbols){
            auto nxt = lr0_goto(states[cur], sym, grammar);
            if(nxt.empty()){
                continue;
            }

            //Only add the state if it is not already in the collection
            auto k = key0(nxt);
            bool found = false;
            for(auto &e: keys){
                if(e == k){
                    found = true;
                    break;
                }
            }

            if(!found){
                states.push_back(nxt);
                keys.push_back(k);
                q.push((int)states.size() - 1);
            }
        }
    }

    output_text = lr0_collection_to_string(states);
    return states;
}

//Helper: builds a sorted key for a set of LR(1) items (used for state deduplication)
static vector<string> key1(vector<lr1_item_class> items){
    vector<string> k;
    for(auto item: items){
        k.push_back(item.item_string());
    }
    sort(k.begin(), k.end());
    return k;
}

//Converts a collection of LR(1) states to a printable string
string lr1_collection_to_string(vector<vector<lr1_item_class>> states){
    string out = "";
    for(int i = 0; i < (int)states.size(); i++){
        out += "I" + to_string(i) + ":\n";
        for(auto item: states[i]){
            out += "    " + item.item_string() + "\n";
        }
        out += "\n";
    }
    return out;
}

//Computes the LR(1) closure of a set of items
vector<lr1_item_class> lr1_closure(vector<lr1_item_class> items, grammar_class grammar){
    vector<lr1_item_class> closure = items;
    map<string, vector<string>> first_set = grammar.get_first_set();
    bool changed = true;

    while(changed){
        changed = false;

        for(int i = 0; i < (int)closure.size(); i++){
            auto item = closure[i];
            string sym = item.next_symbol();

            //Only expand non-terminals after the dot
            if(sym == "" || !is_non_terminal_symbol(sym)){
                continue;
            }

            //Compute the lookaheads for the new items: First(beta + current lookahead)
            vector<string> beta;
            vector<string> prod = item.get_production();
            for(int j = item.get_dot_position() + 1; j < (int)prod.size(); j++){
                beta.push_back(prod[j]);
            }
            beta.push_back(item.get_lookahead());

            vector<string> lookaheads = first_of_sequence(beta, first_set);

            for(auto rule: grammar.get_rules()){
                if(rule.get_head() != sym){
                    continue;
                }
                for(string rhs: rule.get_productions()){
                    vector<string> prod2 = split_production(rhs);
                    for(string la: lookaheads){
                        if(la == "@"){
                            continue;
                        }
                        lr1_item_class ni(sym, prod2, 0, la);
                        if(!lr1_item_exists(closure, ni)){
                            closure.push_back(ni);
                            changed = true;
                        }
                    }
                }
            }
        }
    }

    sort(closure.begin(), closure.end(), [](lr1_item_class a, lr1_item_class b){
        return a.item_string() < b.item_string();
    });
    return closure;
}

//Computes the LR(1) goto set for a given symbol
vector<lr1_item_class> lr1_goto(vector<lr1_item_class> items, string symbol, grammar_class grammar){
    vector<lr1_item_class> moved;

    for(auto item: items){
        if(item.next_symbol() == symbol){
            auto x = item;
            x.advance_dot();
            moved.push_back(x);
        }
    }

    if(moved.empty()){
        return moved;
    }

    return lr1_closure(moved, grammar);
}

//Builds the canonical LR(1) collection of item sets
vector<vector<lr1_item_class>> lr1_canonical_collection(grammar_class grammar, string &output_text){
    vector<vector<lr1_item_class>> states;
    vector<vector<string>> keys;
    queue<int> q;

    vector<rule_class> rules = grammar.get_rules();
    if(rules.empty()){
        output_text = "";
        return states;
    }

    //Construct the initial state from the augmented start rule with $ as lookahead
    vector<string> start_rhs = split_production(rules[0].get_productions()[0]);
    vector<lr1_item_class> start{ lr1_item_class(rules[0].get_head(), start_rhs, 0, "$") };
    start = lr1_closure(start, grammar);
    states.push_back(start);
    keys.push_back(key1(start));
    q.push(0);

    vector<string> symbols = grammar_symbols_for_items(grammar);

    //Process each state in the queue
    while(!q.empty()){
        int cur = q.front();
        q.pop();

        for(string sym: symbols){
            auto nxt = lr1_goto(states[cur], sym, grammar);
            if(nxt.empty()){
                continue;
            }

            //Only add the state if it is not already in the collection
            auto k = key1(nxt);
            bool found = false;
            for(auto &e: keys){
                if(e == k){
                    found = true;
                    break;
                }
            }

            if(!found){
                states.push_back(nxt);
                keys.push_back(k);
                q.push((int)states.size() - 1);
            }
        }
    }

    output_text = lr1_collection_to_string(states);
    return states;
}
