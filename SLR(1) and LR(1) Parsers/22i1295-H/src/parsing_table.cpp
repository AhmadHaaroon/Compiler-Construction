//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>

#include <algorithm>

//File headers
#include "parsing_table.h"

using namespace std;

//Helper: splits an input string into a list of trimmed tokens
static vector<string> pt_split_tokens(string input){
    vector<string> out;
    string tok;
    stringstream ss(input);
    while(ss >> tok){
        out.push_back(space_trimmer(tok));
    }
    return out;
}

//Splits an input string into a list of tokens (public-facing wrapper)
vector<string> input_split(string input){
    return pt_split_tokens(input);
}

//Helper: pops n (symbol, node) pairs off the symbol stack and returns them in order
static vector<pair<string, tree_node_class*>> pt_pop_nodes(vector<pair<string, tree_node_class*>> &st, int n){
    vector<pair<string, tree_node_class*>> out;
    for(int i = 0; i < n; i++){
        out.push_back(st.back());
        st.pop_back();
    }
    reverse(out.begin(), out.end());
    return out;
}

//Runs a bottom-up parse on the given input string using the provided parsing table
bool bottom_up_parse(grammar_class grammar, parsing_table_class table, string input_string,
                     tree_class &parse_tree, error_handler_class &error_handler, string &trace){
    //Tokenize the input and ensure it ends with $
    vector<string> input = pt_split_tokens(input_string);
    if(input.empty() || input.back() != "$"){
        input.push_back("$");
    }

    vector<rule_class> rules = grammar.get_rules();
    if(rules.empty()){
        return false;
    }

    //Initialize state and symbol stacks
    vector<int> state_stack{0};
    vector<pair<string, tree_node_class*>> sym_stack;

    //Build the trace header
    stringstream ss;
    ss << "Input: ";
    for(int i = 0; i < (int)input.size(); i++){
        ss << input[i];
        if(i != (int)input.size() - 1){
            ss << " ";
        }
    }
    ss << "\n";
    ss << "Step | Stack | Input | Action\n";
    ss << "-----|--------------------------|----------------------------|---------------------------\n";

    int index = 0, step = 1;

    //Lambda to produce a compact state stack string for tracing
    auto stack_string = [&](){
        string out = "";
        for(int i = (int)state_stack.size() - 1; i >= 0; i--){
            out += to_string(state_stack[i]);
            if(i != 0){
                out += " ";
            }
        }
        return out;
    };

    bool accepted = false;

    while(true){
        int state = state_stack.back();
        string a = input[index];
        string action = table.get_action(state, a);

        //Print current step
        ss << step++ << " | " << stack_string() << " | ";
        for(int i = index; i < (int)input.size(); i++){
            ss << input[i];
            if(i != (int)input.size() - 1){
                ss << " ";
            }
        }
        ss << " | ";

        //Error: no action defined
        if(action == ""){
            error_handler.add_error(syntax_error_message("valid token", a, index + 1));
            ss << "ERROR\n";
            break;
        }

        //Accept action
        if(action == "accept"){
            ss << "ACCEPT\n";
            accepted = true;
            break;
        }

        //Shift action
        if(action[0] == 's'){
            int nxt = stoi(action.substr(1));
            tree_node_class* n = new tree_node_class(a);
            sym_stack.push_back({a, n});
            state_stack.push_back(nxt);
            index++;
            ss << "shift " << nxt << "\n";
            continue;
        }

        //Reduce action
        if(action[0] == 'r'){
            string prod = action.substr(1);
            size_t pos = prod.find("->");
            string lhs = space_trimmer(prod.substr(0, pos));
            string rhs = space_trimmer(prod.substr(pos + 2));
            vector<string> parts = split_production(rhs);

            //Pop symbols off the stack (unless reducing by an epsilon production)
            vector<pair<string, tree_node_class*>> children;
            if(!(parts.size() == 1 && is_epsilon_symbol(parts[0]))){
                children = pt_pop_nodes(sym_stack, (int)parts.size());
                for(int i = 0; i < (int)parts.size(); i++){
                    state_stack.pop_back();
                }
            }

            //Build the new tree node for the reduced non-terminal
            tree_node_class* lhs_node = new tree_node_class(lhs);
            for(auto &c: children){
                lhs_node->add_child(c.second);
            }
            if(parts.size() == 1 && is_epsilon_symbol(parts[0])){
                lhs_node->add_child(new tree_node_class("@"));
            }

            sym_stack.push_back({lhs, lhs_node});

            //Look up the goto state after the reduction
            int goto_state = table.get_goto(state_stack.back(), lhs);
            if(goto_state < 0){
                error_handler.add_error(generic_error_message("missing goto", index + 1));
                ss << "ERROR\n";
                break;
            }

            state_stack.push_back(goto_state);
            ss << "reduce " << lhs << " -> " << rhs << "\n";
            continue;
        }

        //Unknown action
        error_handler.add_error(generic_error_message("invalid parser action", index + 1));
        ss << "ERROR\n";
        break;
    }

    //Set the root of the parse tree if parsing succeeded
    if(accepted && !sym_stack.empty()){
        parse_tree.set_root(sym_stack.back().second);
    }

    trace = ss.str();
    return accepted;
}
