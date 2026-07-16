//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

//Function prototypes
vector<string> production_split(string);
vector<string> input_split(string);
bool is_non_terminal(string);
bool is_epsilon(string);
bool set_contains(vector<string>, string);
void add_unique(vector<string> &, string);
vector<string> first_of_production(string, map<string, vector<string>>);
bool ll1_parse_input(grammar_class, string, tree_class &, error_handler_class &, string &);

//Helper functions
vector<string> production_split(string production){
    vector<string> symbols;
    stringstream production_stream(production);
    string symbol;

    while(production_stream >> symbol){
        symbols.push_back(symbol);
    }

    return symbols;
}

vector<string> input_split(string input){
    vector<string> tokens;
    stringstream input_stream(input);
    string token;

    while(input_stream >> token){
        tokens.push_back(space_trimmer(token));
    }

    return tokens;
}

bool is_non_terminal(string symbol){
    if(symbol.size()==0){
        return false;
    }

    if(symbol[0]>='A' && symbol[0]<='Z'){
        return true;
    }

    return false;
}

bool is_epsilon(string symbol){
    if(symbol=="@" || symbol=="epsilon"){
        return true;
    }

    return false;
}

bool set_contains(vector<string> entry, string symbol){
    for(string item: entry){
        if(item == symbol){
            return true;
        }
    }

    return false;
}

void add_unique(vector<string> &entry, string symbol){
    if(set_contains(entry, symbol)==false){
        entry.push_back(symbol);
    }
}

vector<string> first_of_production(string production, map<string, vector<string>> first_set){
    vector<string> result;

    production = space_trimmer(production);

    if(production=="" || is_epsilon(production)==true){
        add_unique(result, "@");
        return result;
    }

    vector<string> symbols = production_split(production);
    bool all_nullable = true;

    for(string symbol: symbols){
        symbol = space_trimmer(symbol);

        if(is_epsilon(symbol)==true){
            add_unique(result, "@");
            all_nullable = false;
            break;
        }

        if(is_non_terminal(symbol)==false){
            add_unique(result, symbol);
            all_nullable = false;
            break;
        }

        bool null_found = false;
        vector<string> first_symbols = first_set[symbol];

        for(string first_symbol: first_symbols){
            if(first_symbol=="@"){
                null_found = true;
            }
            else{
                add_unique(result, first_symbol);
            }
        }

        if(null_found==false){
            all_nullable = false;
            break;
        }
    }

    if(all_nullable==true){
        add_unique(result, "@");
    }

    return result;
}

//LL(1) parsing table construction function
grammar_class parsing_table_computation(grammar_class grammar){
    vector<rule_class> rules(grammar.get_rules());
    map<string, vector<string>> first_set, follow_set;
    map<string, map<string, string>> parsing_table;
    vector<string> terminals;
    bool conflict_found = false;

    first_set = grammar.get_first_set();
    follow_set = grammar.get_follow_set();

    //Collect the terminals used as table columns
    for(auto &entry: first_set){
        for(string symbol: entry.second){
            if(symbol!="@"){
                add_unique(terminals, symbol);
            }
        }
    }
    for(auto &entry: follow_set){
        for(string symbol: entry.second){
            add_unique(terminals, symbol);
        }
    }

    sort(terminals.begin(), terminals.end());
    vector<string>::iterator dollar_position = find(terminals.begin(), terminals.end(), "$");
    if(dollar_position != terminals.end()){
        terminals.erase(dollar_position);
        terminals.push_back("$");
    }

    //Fill the table
    for(rule_class rule: rules){
        string head = rule.get_head();

        for(string production: rule.get_productions()){
            string clean_production = space_trimmer(production);
            vector<string> production_first = first_of_production(clean_production, first_set);
            bool null_found = set_contains(production_first, "@");

            for(string symbol: production_first){
                if(symbol!="@"){
                    if(parsing_table[head][symbol].size()>0 && parsing_table[head][symbol] != clean_production){
                        cout<<"Conflict detected in parsing table at M["<<head<<", "<<symbol<<"]"<<endl;
                        cout<<"Existing production: "<<parsing_table[head][symbol]<<endl;
                        cout<<"New production:      "<<clean_production<<endl;
                        conflict_found = true;
                    }
                    else{
                        parsing_table[head][symbol] = clean_production;
                    }
                }
            }

            if(null_found==true){
                for(string symbol: follow_set[head]){
                    if(parsing_table[head][symbol].size()>0 && parsing_table[head][symbol] != clean_production){
                        cout<<"Conflict detected in parsing table at M["<<head<<", "<<symbol<<"]"<<endl;
                        cout<<"Existing production: "<<parsing_table[head][symbol]<<endl;
                        cout<<"New production:      "<<clean_production<<endl;
                        conflict_found = true;
                    }
                    else{
                        parsing_table[head][symbol] = clean_production;
                    }
                }
            }
        }
    }

    //Save table in grammar object
    grammar.set_parsing_table(parsing_table);

    //Print table
    cout<<"LL(1) Parsing Table:"<<endl;
    cout<<"      ";
    for(string terminal: terminals){
        cout<<terminal<<"\t";
    }
    cout<<endl;

    for(rule_class rule: rules){
        string head = rule.get_head();
        cout<<head<<"\t";

        if(head.size()<8){
            cout<<"\t";
        }

        for(string terminal: terminals){
            if(parsing_table[head].find(terminal) != parsing_table[head].end()){
                cout<<parsing_table[head][terminal];
            }
            else{
                cout<<"-";
            }
            cout<<"\t";
        }
        cout<<endl;
    }

    if(conflict_found==true){
        cout<<endl<<"Grammar is not LL(1) because at least one table cell has more than one production."<<endl;
    }

    cout<<endl;

    return grammar;
}

//CHANGED: stack-based LL(1) parser used by the final submission
bool ll1_parse_input(grammar_class grammar, string input_string, tree_class &parse_tree,
                     error_handler_class &error_handler, string &parse_trace){
    vector<rule_class> rules = grammar.get_rules();
    map<string, map<string, string>> parsing_table = grammar.get_parsing_table();
    vector<string> input_tokens = input_split(input_string);
    stack_class parsing_stack;
    vector<tree_node_class*> node_stack;
    stringstream trace;
    bool accepted = false;

    if(rules.size()==0){
        error_handler.add_error("No grammar rules found.");
        parse_trace = "";
        return false;
    }

    if(input_tokens.size()==0 || input_tokens.back()!="$"){
        input_tokens.push_back("$");
    }

    string start_symbol = rules[0].get_head();
    parse_tree.set_root(start_symbol);
    parsing_stack.initialize(start_symbol);
    node_stack.push_back(parse_tree.get_root());

    trace<<"Input: "<<input_string<<endl;
    trace<<"Step | Stack | Input | Action"<<endl;
    trace<<"-----|--------------------------|------------|---------------------------"<<endl;

    int index = 0;
    int step = 1;

    while(parsing_stack.empty()==false){
        string stack_top = parsing_stack.top();
        string current_input = input_tokens[index];

        trace<<step++<<" | ";
        trace<<parsing_stack.stack_string()<<" | ";

        for(int i=index; i<input_tokens.size(); i++){
            trace<<input_tokens[i];
            if(i!=input_tokens.size()-1){
                trace<<" ";
            }
        }
        trace<<" | ";

        if(stack_top=="$"){
            if(current_input=="$"){
                trace<<"ACCEPT"<<endl;
                accepted = true;
                break;
            }
            else{
                string err = syntax_error_message(stack_top, current_input, index+1);
                error_handler.add_error(err);
                trace<<"ERROR: "<<current_input<<endl;
                break;
            }
        }

        tree_node_class* current_node = NULL;
        if(node_stack.size()>0){
            current_node = node_stack.back();
        }

        if(is_non_terminal(stack_top)==false){
            if(stack_top == current_input){
                trace<<"Match "<<current_input<<endl;
                parsing_stack.pop();
                if(node_stack.size()>0){
                    node_stack.pop_back();
                }
                index++;
            }
            else{
                error_handler.add_error(syntax_error_message(stack_top, current_input, index+1));
                trace<<"ERROR"<<endl;
                break;
            }
        }
        else{
            if(parsing_table[stack_top].find(current_input) == parsing_table[stack_top].end()){
                error_handler.add_error(syntax_error_message(stack_top, current_input, index+1));
                trace<<"ERROR"<<endl;
                break;
            }

            string production = space_trimmer(parsing_table[stack_top][current_input]);
            vector<string> rhs = production_split(production);

            trace<<stack_top<<" -> "<<production<<endl;

            parsing_stack.pop();
            if(node_stack.size()>0){
                node_stack.pop_back();
            }

            if(rhs.size()==1 && is_epsilon(rhs[0])==true){
                if(current_node!=NULL){
                    current_node->add_child("@");
                }
                continue;
            }

            vector<tree_node_class*> created_nodes;
            for(string symbol: rhs){
                tree_node_class* child = new tree_node_class(symbol);
                if(current_node!=NULL){
                    current_node->add_child(child);
                }
                created_nodes.push_back(child);
            }

            for(int i=(int)rhs.size()-1; i>=0; i--){
                if(is_epsilon(rhs[i])==false){
                    parsing_stack.push(rhs[i]);
                    node_stack.push_back(created_nodes[i]);
                }
            }
        }
    }

    if(accepted==true){
        trace<<"Parsing completed successfully. The input string is accepted."<<endl;
    }
    else if(error_handler.has_errors()==true){
        trace<<"Parsing stopped due to an error."<<endl;
    }
    else{
        trace<<"Parsing stopped."<<endl;
    }

    parse_trace = trace.str();
    return accepted;
}