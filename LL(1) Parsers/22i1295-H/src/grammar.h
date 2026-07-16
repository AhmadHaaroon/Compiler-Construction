//Libraries
#include <sstream>

#include <string>
#include <vector>
#include <map>

using namespace std;

//Function prototypes
string space_trimmer(const string &);

//Rule class used to store individual rules, with LHS(head) and RHS(productions)
class rule_class{
    string head;
    vector<string> productions;

    public:
        //Constructors; initialize the head and set the productions
        rule_class(string head, string productions="@"){
            this->head = head;
            if(productions!="@"){
                stringstream production_stream(productions);
                string production_line;

                while(getline(production_stream, production_line,'|')){
                    //Remove whitespaces
                    if(production_line.size()>0){
                        production_line = space_trimmer(production_line);
                    }
                    //If the production is empty (aka it only had whitespaces), enter in null/epsilon
                    if(production_line==""){
                        this->productions.push_back("@");
                    }
                    //Otherwise, add in production
                    this->productions.push_back(production_line);
                }
            }
            else{
                this->productions.push_back("@");
            }
        }

        rule_class(string head, vector<string> productions){
            this->head=head;
            this->productions=productions;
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
        grammar_class(string grammar){
            stringstream grammar_stream(grammar);
            string grammar_line;

            while(getline(grammar_stream, grammar_line)){
                //If the line is empty, continue
                if(grammar_line.empty() == true){
                    continue;
                }

                //Else, split the LHS nad RHS
                int arrow_position = grammar_line.find("->");
                string left_side = grammar_line.substr(0,arrow_position-1);
                string right_side = grammar_line.substr(arrow_position+2);

                //Push these into the ruleset
                rule_class new_rule(left_side,right_side);
                rules.push_back(new_rule);
            }

            first_set = follow_set = {};
            parsing_table = {};
        }

        //Checks if a non-terminal exists, and returns an appended version if it does.
        string check_non_terminal(string non_terminal){
            bool match=true;

            while(match==true){
                match=false;
                for(rule_class rule: rules){
                    if(rule.get_head()==non_terminal){
                        match=true;
                        non_terminal += "Prime";
                    }
                }
            }

            return non_terminal;
        }

        //Removes left factoring from grammar
        void left_factor(){
            //Starting recursive loop to remove left factoring
            bool factoring_found = true;

            while(factoring_found==true){
                factoring_found=false;

                //Process each rule one by one; iterate through a copy of the rule list, so you can edit
                //the original list safely
                vector<rule_class> rules_copy(rules);

                for(int i=0; i<rules.size();i++){
                    //If group only has one production, continue to next ruleset
                    if(rules[i].get_productions().size()==1){
                        continue;
                    }

                    //First, group productions by their first token, so we can apply longest prefix matching
                    map<string, vector<string>> groups;

                    for(string production: rules[i].get_productions()){
                        string key = "";
                        stringstream temp(production);
                        temp >> key;
                        groups[key].push_back(production);
                    }

                    //Start factoring; iterate through each group
                    vector<string> new_productions;
                    for(auto &group : groups){
                        //If group only has one production, push it as it is
                        if(group.second.size()==1){
                            new_productions.push_back(group.second[0]);
                        }
                        //Otherwise, find the longest prefix within the current group
                        else{
                            factoring_found=true;

                            string group_prefix=group.second[0];
                            for(int i=1; i<group.second.size(); i++){
                                string temp = "";
                                for(int j=0; j<min(group_prefix.size(), group.second[i].size()); j++){
                                    if(group_prefix[j]==group.second[i][j]){
                                        temp+=group_prefix[j];
                                    }
                                    else{
                                        break;
                                    }
                                }
                                group_prefix=temp;
                            }

                            //Remove any whitespace (if, e.g., the whole string matches)
                            group_prefix = space_trimmer(group_prefix);

                            //Create the new non-terminal
                            string new_non_terminal = check_non_terminal(rules[i].get_head());

                            //Begin the updates; first update the existing ruleset
                            new_productions.push_back(group_prefix + " " + new_non_terminal);

                            //Now update the new ruleset
                            for(int i=0; i<group.second.size(); i++){
                                //Getting substring and removing whitespace
                                group.second[i] = space_trimmer(group.second[i].substr(group_prefix.size()));
                            }
                            rules_copy.push_back(rule_class(new_non_terminal,group.second));
                        }
                    }
                    
                    //Finally, replace the existing productions of the current rule with the new productions
                    rules_copy[i].set_productions(new_productions);
                }

                rules = rules_copy;
            }
        }

        //Removes indirect left recursion from grammar
        void indirect_recursion(rule_class &A, rule_class &B){
            //Grabbing LHS
            string head_A = A.get_head();
            string head_B = B.get_head();

            //Grabbing RHS
            vector<string> productions_A, productions_B, new_productions_A;
            productions_A = A.get_productions();
            productions_B = B.get_productions();

            //Updating rules
            for (string production: productions_A){
                if(production.substr(0, head_B.size()) == head_B){
                    for(string production_1: productions_B){
                        new_productions_A.push_back(space_trimmer(production_1 + production.substr(head_B.size())));
                    }
                }
                else{
                    new_productions_A.push_back(space_trimmer(production));
                }
            }
            A.set_productions(new_productions_A);
        }

        //Removed direct recursion from grammar
        void direct_recursion(rule_class &A){
            string head = A.get_head();
            //name
            string new_head = check_non_terminal(head);

            vector<string> alphas, betas, productions, new_production_A, new_production_A1;
            //  //,//,rules,newrulesA,neweulesA1
            productions = A.get_productions();

            for (string production:productions){
                if(production.substr(0, head.size())==head){
                    alphas.push_back(space_trimmer(production.substr(head.size())));
                }
                else{
                    betas.push_back(space_trimmer(production));
                }
            }

            //If there is no left recursion, exit
            if(!alphas.size()){
                return;
            }

            if(!betas.size()){
                new_production_A.push_back(space_trimmer(new_head));
            }
            for(string beta: betas){
                new_production_A.push_back(space_trimmer(beta + " " + new_head));
            }
            for(string alpha: alphas){
                new_production_A1.push_back(space_trimmer(alpha + " " + new_head));
            }
            new_production_A1.push_back("@");

            A.set_productions(new_production_A);

            rule_class new_rule(new_head,new_production_A1);
            rules.push_back(new_rule);
        }

        //Call left recursion removal functions
        void left_recursion(){
            int size = rules.size();

            for(int i=0; i<size; i++){
                for(int j=0; j<i; j++){
                    indirect_recursion(rules[i],rules[j]);
                }
                direct_recursion(rules[i]);
            }
        }

        //Output grammar rules
        string output_grammar(){
            //Initialize output string
            string output = "";

            //Grab each rule from the list
            for(auto &rule: rules){
                //Add the head to the output
                output += rule.get_head() + " -> ";

                //Check productions and add them to the output
                vector<string>productions = rule.get_productions();
                output += productions[0];
                for(int i=1; i<productions.size();i++){
                    output += " | " + productions[i];
                }
                output += "\n";
            }

            return output;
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

        //Setters
        void set_first_set(map<string, vector<string>> first_set){
            this->first_set=first_set;
        }
        void set_follow_set(map<string, vector<string>> follow_set){
            this->follow_set=follow_set;
        }
        void set_parsing_table(map<string, map<string, string>> parsing_table){
            this->parsing_table = parsing_table;
        }
};

//White space remove
string space_trimmer(const string &production){
    int start=0, end = production.size()-1;
    while(start<=end && production[start]==' '){
        start++;
    }
    while(end>=start && production[end]==' '){
        end--;
    }

    if(start<=end){
        return production.substr(start,end-start+1);
    }
    return "";
}