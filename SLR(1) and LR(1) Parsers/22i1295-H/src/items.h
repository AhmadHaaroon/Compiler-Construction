#ifndef ITEMS_H
#define ITEMS_H

//Libraries
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <algorithm>

//File headers
#include "grammar.h"

using namespace std;

//LR(0) item class used to represent a single item in a canonical collection state
class lr0_item_class{
    string head;
    vector<string> production;
    int dot_position;

    public:
        //Constructors
        lr0_item_class(string head="", vector<string> production=vector<string>(), int dot_position=0){
            this->head = head;
            this->production = production;
            this->dot_position = dot_position;
        }

        //Getters
        string get_head(){
            return head;
        }

        vector<string> get_production(){
            return production;
        }

        int get_dot_position(){
            return dot_position;
        }

        string next_symbol(){
            if(dot_position < (int)production.size()){
                return production[dot_position];
            }
            return "";
        }

        //Advances the dot one position to the right
        void advance_dot(){
            dot_position++;
        }

        //Comparison helpers
        bool same_item(lr0_item_class other){
            return head == other.head && production == other.production && dot_position == other.dot_position;
        }

        //Printing
        string item_string(){
            string out = head + " -> ";
            for(int i = 0; i < (int)production.size(); i++){
                if(i == dot_position){
                    out += ". ";
                }
                out += production[i];
                if(i != (int)production.size() - 1){
                    out += " ";
                }
            }
            if(dot_position == (int)production.size()){
                out += " .";
            }
            return out;
        }
};

//LR(1) item class used to represent a single item with a lookahead token
class lr1_item_class{
    string head;
    vector<string> production;
    int dot_position;
    string lookahead;

    public:
        //Constructors
        lr1_item_class(string head="", vector<string> production=vector<string>(), int dot_position=0, string lookahead="$"){
            this->head = head;
            this->production = production;
            this->dot_position = dot_position;
            this->lookahead = lookahead;
        }

        //Getters
        string get_head(){
            return head;
        }

        vector<string> get_production(){
            return production;
        }

        int get_dot_position(){
            return dot_position;
        }

        string get_lookahead(){
            return lookahead;
        }

        string next_symbol(){
            if(dot_position < (int)production.size()){
                return production[dot_position];
            }
            return "";
        }

        //Advances the dot one position to the right
        void advance_dot(){
            dot_position++;
        }

        //Comparison helpers
        bool same_core(lr1_item_class other){
            return head == other.head && production == other.production && dot_position == other.dot_position;
        }

        bool same_item(lr1_item_class other){
            return same_core(other) && lookahead == other.lookahead;
        }

        //Printing
        string item_string(){
            string out = head + " -> ";
            for(int i = 0; i < (int)production.size(); i++){
                if(i == dot_position){
                    out += ". ";
                }
                out += production[i];
                if(i != (int)production.size() - 1){
                    out += " ";
                }
            }
            if(dot_position == (int)production.size()){
                out += " .";
            }
            out += ", " + lookahead;
            return out;
        }
};

//Function prototypes
vector<string> grammar_non_terminals(grammar_class grammar);
vector<string> grammar_terminals(grammar_class grammar);
vector<string> grammar_symbols_for_items(grammar_class grammar);

vector<lr0_item_class> lr0_closure(vector<lr0_item_class> items, grammar_class grammar);
vector<lr0_item_class> lr0_goto(vector<lr0_item_class> items, string symbol, grammar_class grammar);
vector<vector<lr0_item_class>> lr0_canonical_collection(grammar_class grammar, string &output_text);
string lr0_collection_to_string(vector<vector<lr0_item_class>> states);

vector<lr1_item_class> lr1_closure(vector<lr1_item_class> items, grammar_class grammar);
vector<lr1_item_class> lr1_goto(vector<lr1_item_class> items, string symbol, grammar_class grammar);
vector<vector<lr1_item_class>> lr1_canonical_collection(grammar_class grammar, string &output_text);
string lr1_collection_to_string(vector<vector<lr1_item_class>> states);

#endif
