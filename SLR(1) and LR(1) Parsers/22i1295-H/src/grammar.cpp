//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>

#include <algorithm>
#include <cctype>

//File headers
#include "grammar.h"

using namespace std;

//White space trimmer
string space_trimmer(const string &s){
    int start = 0, end = (int)s.size() - 1;
    while(start <= end && isspace((unsigned char)s[start])){
        start++;
    }
    while(end >= start && isspace((unsigned char)s[end])){
        end--;
    }
    if(start > end){
        return "";
    }
    return s.substr(start, end - start + 1);
}

//Splits a string into tokens by whitespace
vector<string> split_space(string s){
    vector<string> out;
    string tok;
    stringstream ss(s);
    while(ss >> tok){
        out.push_back(tok);
    }
    return out;
}

//Splits a production string into its symbol tokens
vector<string> split_production(string s){
    return split_space(s);
}

//Joins a list of symbols into a single production string
string join_production(vector<string> parts){
    string out = "";
    for(int i = 0; i < (int)parts.size(); i++){
        out += parts[i];
        if(i != (int)parts.size() - 1){
            out += " ";
        }
    }
    return out;
}

//Returns true if the symbol is a non-terminal (starts with uppercase)
bool is_non_terminal_symbol(string s){
    return s.size() > 0 && isupper((unsigned char)s[0]);
}

//Returns true if the symbol is epsilon (@)
bool is_epsilon_symbol(string s){
    return s == "@" || s == "epsilon";
}

//Helper to find the next available prime name for a non-terminal
static string next_prime_name(grammar_class grammar, string head){
    string candidate = head + "Prime";
    while(grammar.non_terminal_exists(candidate)){
        candidate += "Prime";
    }
    return candidate;
}

//Augments the grammar by prepending a new start rule
grammar_class grammar_augment(grammar_class grammar){
    vector<rule_class> rules = grammar.get_rules();
    if(rules.empty()){
        return grammar;
    }

    //Create the augmented start symbol
    string start = rules[0].get_head();
    string aug = next_prime_name(grammar, start);

    //Build the new rule list with the augmented rule first
    vector<rule_class> new_rules;
    new_rules.push_back(rule_class(aug, vector<string>{start}));
    for(auto &r: rules){
        new_rules.push_back(r);
    }

    grammar.set_rules(new_rules);
    return grammar;
}
