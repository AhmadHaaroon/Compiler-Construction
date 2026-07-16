//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>
#include <map>
#include <queue>

#include <algorithm>

//File headers and cpps
#include "first_follow.h"

using namespace std;

//First and Follow set computation function
grammar_class first_follow_computation(grammar_class grammar){
    //Process each rule one by one
    vector<rule_class> rules(grammar.get_rules());

    //Declaring first and follow sets
    map<string, vector<string>> first_set, follow_set;

    //Computing first sets
    cout<<"First set:"<<endl;
    first_set = first_computation(first_set, rules);
    for(auto& entry: first_set){
        cout<<".    "<<entry.first<<" : { "<<entry.second[0];
        for(int i=1;i<entry.second.size();i++){
            cout<<" , "<<entry.second[i];
        }
        cout<<" }"<<endl;
    }

    //Computing follow sets
    cout<<"Follow set:"<<endl;
    follow_set = follow_computation(follow_set, rules, first_set);
    for(auto& entry: follow_set){
        cout<<".    "<<entry.first<<" : { "<<entry.second[0];
        for(int i=1;i<entry.second.size();i++){
            cout<<" , "<<entry.second[i];
        }
        cout<<" }"<<endl;
    }

    cout<<endl;

    grammar.set_first_set(first_set);
    grammar.set_follow_set(follow_set);

    return grammar;
}