//Libraries
#include <iostream>
#include <sstream>

#include <string>
#include <vector>

using namespace std;

//Error handler class used to store and print parsing errors
class error_handler_class{
    vector<string> errors;

    public:
        //Constructors
        error_handler_class(){
        }

        //Setters
        void set_errors(vector<string> errors){
            this->errors = errors;
        }

        void add_error(string error){
            errors.push_back(error);
        }

        void clear_errors(){
            errors.clear();
        }

        //Getters
        vector<string> get_errors(){
            return errors;
        }

        bool has_errors(){
            return errors.size()>0;
        }

        //Printing
        void print_errors(){
            for(string error: errors){
                cout<<error<<endl;
            }
        }
};

//Helper function used to build a syntax error message
string syntax_error_message(string expected, string found, int position){
    stringstream message;
    message<<"Syntax Error at token "<<position<<": expected "<<expected<<" but found "<<found;
    return message.str();
}

//Helper function used to report a generic parsing error
string generic_error_message(string message, int position){
    stringstream output;
    output<<"Error at token "<<position<<": "<<message;
    return output.str();
}