#ifndef GRAMMAR_H
#define GRAMMAR_H

//Libraries
#include <sstream>

#include <string>
#include <vector>
#include <map>

using namespace std;

//Function prototypes
string space_trimmer(const string &);
vector<string> split_space(string);
vector<string> split_production(string);
string join_production(vector<string>);
bool is_non_terminal_symbol(string);
bool is_epsilon_symbol(string);

//Rule class used to store individual rules, with LHS(head) and RHS(productions)
class rule_class{
    string head;
    vector<string> productions;

    public:
        //Constructors; initialize the head and set the productions
        rule_class(string head="", string productions="@"){
            this->head = head;
            if(productions != "@"){
                stringstream ss(productions);
                string line;
                while(getline(ss, line, '|')){
                    line = space_trimmer(line);
                    //If the production is empty (aka it only had whitespaces), enter in null/epsilon
                    if(line == ""){
                        line = "@";
                    }
                    this->productions.push_back(line);
                }
            }
            else{
                this->productions.push_back("@");
            }
        }

        rule_class(string head, vector<string> productions){
            this->head = head;
            this->productions = productions;
        }

        //Setters
        void set_productions(vector<string> productions){
            this->productions = productions;
        }

        //Getters
        string get_head(){
            return head;
        }

        vector<string> get_productions(){
            return productions;
        }
};

//Grammar class used to keep track of rules within each grammar
class grammar_class{
    vector<rule_class> rules;
    map<string, vector<string>> first_set, follow_set;
    map<string, map<string, string>> parsing_table;

    public:
        //Constructor; read each line and extract rule, and store it in the rule list
        grammar_class(string grammar=""){
            stringstream ss(grammar);
            string line;
            while(getline(ss, line)){
                line = space_trimmer(line);
                //If the line is empty, continue
                if(line == ""){
                    continue;
                }
                //Else, split the LHS and RHS
                int pos = (int)line.find("->");
                if(pos < 0){
                    continue;
                }
                string lhs = space_trimmer(line.substr(0, pos));
                string rhs = space_trimmer(line.substr(pos + 2));
                rules.push_back(rule_class(lhs, rhs));
            }
        }

        //Setters
        void set_rules(vector<rule_class> rules){
            this->rules = rules;
        }

        void set_first_set(map<string, vector<string>> first_set){
            this->first_set = first_set;
        }

        void set_follow_set(map<string, vector<string>> follow_set){
            this->follow_set = follow_set;
        }

        void set_parsing_table(map<string, map<string, string>> parsing_table){
            this->parsing_table = parsing_table;
        }

        //Getters
        vector<rule_class> get_rules(){
            return rules;
        }

        map<string, vector<string>> get_first_set(){
            return first_set;
        }

        map<string, vector<string>> get_follow_set(){
            return follow_set;
        }

        map<string, map<string, string>> get_parsing_table(){
            return parsing_table;
        }

        //Output grammar rules
        string output_grammar(){
            string out = "";
            for(rule_class r: rules){
                out += r.get_head() + " -> ";
                vector<string> p = r.get_productions();
                for(int i = 0; i < (int)p.size(); i++){
                    out += p[i];
                    if(i != (int)p.size() - 1){
                        out += " | ";
                    }
                }
                out += "\n";
            }
            return out;
        }

        //Checks if a non-terminal exists in the grammar
        bool non_terminal_exists(string non_terminal){
            for(rule_class r: rules){
                if(r.get_head() == non_terminal){
                    return true;
                }
            }
            return false;
        }
};

//Augments the grammar by adding a new start rule
grammar_class grammar_augment(grammar_class grammar);

#endif
