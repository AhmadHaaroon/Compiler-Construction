#ifndef FIRST_FOLLOW_H
#define FIRST_FOLLOW_H

//Libraries
#include <string>
#include <vector>
#include <map>

//File headers
#include "grammar.h"

using namespace std;

//Function prototypes
grammar_class first_follow_computation(grammar_class grammar);
vector<string> first_of_sequence(vector<string> symbols, map<string, vector<string>> first_set);

#endif
