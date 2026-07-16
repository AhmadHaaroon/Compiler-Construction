//Libraries
#include <iostream>
#include <sstream>

#include <string>

//File headers and cpps
#include "grammar.h"

using namespace std;

//Grammar transformation function
grammar_class grammar_transformation(grammar_class grammar){
    //Remove left factoring
    cout<<"Original grammar: "<<endl<<grammar.output_grammar()<<endl;
    cout<<"Removing left factoring in grammar..."<<endl;
    grammar.left_factor();
    cout<<"New grammar: "<<endl<<grammar.output_grammar()<<endl;

    //Remove left recursions
    cout<<"Removing left recursion in grammar..."<<endl;
    grammar.left_recursion();
    cout<<"New grammar: "<<endl<<grammar.output_grammar()<<endl;

    return grammar;
}