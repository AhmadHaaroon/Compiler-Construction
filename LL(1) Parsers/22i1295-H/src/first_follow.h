//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>
#include <queue>

#include <algorithm>

using namespace std;

//Prototypes
map<string, vector<string>> first_computation(map<string, vector<string>>, vector<rule_class>);
map<string, vector<string>> follow_computation(map<string, vector<string>>, vector<rule_class>,
                                                map<string, vector<string>>);
void follow_help(map<string, vector<string>> &, vector<rule_class>, map<string, vector<string>>, int);

//First set function
map<string, vector<string>> first_computation(map<string, vector<string>> first_set, vector<rule_class> rules){
    //Determining first sets
    //Iterating through a rule...
    for(int i=0; i<rules.size();i++){
        queue<string> Q;
        //...and the productions for each rule, grabbing all the first characters from each production
        for(string production: rules[i].get_productions()){
            stringstream production_stream(production);
            string production_first;
            getline(production_stream, production_first,' ');
            Q.push(production_first);
        }
        
        //Process the queue sequentially
        while(Q.empty()==false){
            string first_character = space_trimmer(Q.front());
            Q.pop();

            //Case one; character is a terminal or a null; add it to the first set
            if(first_character[0]<'A' || first_character[0]>'Z'){
                first_set[rules[i].get_head()].push_back(first_character);
            }
            //Case two; character is a non-terminal; grab the non-terminals first values and add them to the
            //queue
            else{
                int j;
                for(j=0; j<rules.size(); j++){
                    if(rules[j].get_head() == first_character){
                        break;
                    }
                }

                for(string production: rules[j].get_productions()){
                    stringstream production_stream(production);
                    string production_first;
                    getline(production_stream, production_first,' ');
                    Q.push(production_first);
                }
            }
        }
    }
    

    return first_set;
}

//Follow set function
map<string, vector<string>> follow_computation(map<string, vector<string>> follow_set, vector<rule_class> rules,
                                                map<string, vector<string>> first_set){
    //Determining follow sets. Add $ to start symbol's follow
    follow_set[rules[0].get_head()].push_back("$");

    //Iterating through rules
    for(int i=0; i<rules.size();i++){
        //If follow set for the current rule already exists, skip it
        if(i!=0 && follow_set[rules[i].get_head()].size()>0){
            continue;
        }
        //Checking rule head existence in other productions
        for(int j=0; j<rules.size();j++){
            for(string production: rules[j].get_productions()){
                //If head found in production, check the symbol afterwards
                size_t pos = production.find(rules[i].get_head());
                if(pos != string::npos && (production[pos + rules[i].get_head().size()] == ' ' ||
                                            production.size() == pos + rules[i].get_head().size())){

                    string symbol;
                    if(production.size() == pos + rules[i].get_head().size()){
                        symbol = "@";
                    }
                    else{
                        symbol = space_trimmer(production.substr(pos + rules[i].get_head().size() + 1));
                        stringstream symbol_check(symbol);
                        getline(symbol_check, symbol, ' ');
                    }

                    //Case one; symbol is terminal
                    symbol = space_trimmer(symbol);
                    if((symbol[0]<'A' || symbol[0]>'Z') && symbol[0]!='@'){
                        follow_set[rules[i].get_head()].push_back(symbol);
                    }
                    //Case two; symbol is non-terminal; add first set of non-terminal
                    else if(symbol[0]!='@'){
                        bool null_found=false;
                        
                        //Extracting first set
                        vector<string> first_symbols = first_set[symbol];

                        //If string list contains a null, remove it and set a bool to true
                        auto iterator = remove(first_symbols.begin(), first_symbols.end(), "@");
                        if(iterator != first_symbols.end()){
                            null_found = true;
                            first_symbols.erase(iterator, first_symbols.end());
                        }

                        //Adding first set
                        follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                                first_symbols.begin(),first_symbols.end());

                        //If null found, find the follow set of the head symbol where production was found
                        if(null_found==true){
                            vector<string> set;
                            if(follow_set[rules[j].get_head()].size()==0){
                                follow_help(follow_set, rules, first_set, j);
                            }
                            set = follow_set[rules[j].get_head()];
                            follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                                    set.begin(),set.end());
                        }
                    }
                    //Case three; null symbol
                    else{
                        vector<string> set;
                        if(follow_set[rules[j].get_head()].size()==0){
                            follow_help(follow_set, rules, first_set, j);
                        }
                        set = follow_set[rules[j].get_head()];
                        follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                                set.begin(),set.end());
                    }
                }
            }
        }

        //Cleanup set
        vector<string>& entry = follow_set[rules[i].get_head()];

        sort(entry.begin(),entry.end());
        entry.erase(unique(entry.begin(),entry.end()), entry.end());
    }

    return follow_set;
}

void follow_help(map<string, vector<string>>& follow_set, vector<rule_class> rules,
                    map<string, vector<string>> first_set, int i){

    //Iterating through rules
    for(int j=0; j<rules.size();j++){
        for(string production: rules[j].get_productions()){

            //If head found in production, check the symbol afterwards
            size_t pos = production.find(rules[i].get_head());
            if(pos != string::npos && (production[pos + rules[i].get_head().size()] == ' ' ||
                                        production.size() == pos + rules[i].get_head().size())){

                string symbol;
                if(production.size() == pos + rules[i].get_head().size()){
                    symbol = "@";
                }
                else{
                    symbol = space_trimmer(production.substr(pos + rules[i].get_head().size() + 1));
                    stringstream symbol_check(symbol);
                    getline(symbol_check, symbol, ' ');
                }

                //Case one; symbol is terminal
                symbol = space_trimmer(symbol);
                if((symbol[0]<'A' || symbol[0]>'Z') && symbol[0]!='@'){
                    follow_set[rules[i].get_head()].push_back(symbol);
                }
                //Case two; symbol is non-terminal; add first set of non-terminal
                else if(symbol[0]!='@'){
                    bool null_found=false;
                    
                    //Extracting first set
                    vector<string> first_symbols = first_set[symbol];

                    //If string list contains a null, remove it and set a bool to true
                    auto iterator = remove(first_symbols.begin(), first_symbols.end(), "@");
                    if(iterator != first_symbols.end()){
                        null_found = true;
                        first_symbols.erase(iterator, first_symbols.end());
                    }

                    //Adding first set
                    follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                            first_symbols.begin(),first_symbols.end());

                    //If null found, find the follow set of the head symbol where production was found
                    if(null_found==true){
                        vector<string> set;
                        if(follow_set[rules[j].get_head()].size()==0){
                            follow_help(follow_set, rules, first_set, j);
                        }
                        set = follow_set[rules[j].get_head()];
                        follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                                set.begin(),set.end());
                    }
                }
                //Case three; null symbol
                else{
                    vector<string> set;
                    if(follow_set[rules[j].get_head()].size()==0){
                        follow_help(follow_set, rules, first_set, j);
                    }
                    set = follow_set[rules[j].get_head()];
                    follow_set[rules[i].get_head()].insert(follow_set[rules[i].get_head()].end(),
                                                            set.begin(),set.end());                  
                }
            }
        }
    }
    
    //Cleanup set
    vector<string>& entry = follow_set[rules[i].get_head()];

    sort(entry.begin(),entry.end());
    entry.erase(unique(entry.begin(),entry.end()), entry.end());
}