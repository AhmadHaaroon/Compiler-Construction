//Libraries
#include <iostream>
#include <fstream>
#include <sstream>

#include <string>
#include <vector>

#include <algorithm>

#include <cstdlib>

#include <sys/stat.h>
#include <sys/types.h>

//File headers and cpps
#include "grammar.cpp"
#include "first_follow.cpp"
#include "stack.cpp"
#include "tree.cpp"
#include "error_handler.cpp"
#include "parser.cpp"

using namespace std;

//Function prototypes
string file_read(string);
void write_text_file(string, string);
string first_existing_file(vector<string>);
string build_result_text(bool, error_handler_class);

//Main function
int main(int argc, char* argv[]){
    //Read the grammar and the input string from the input folder
    string grammar_file = "../input/grammar_1.txt";
    string input_file = "../input/input_error.txt";
    string output_folder = "../output/";

    //Create the output folder if it does not already exist
    mkdir(output_folder.c_str(), 0777);

    //Allow optional command-line overrides
    if(argc >= 2){
        grammar_file = argv[1];
    }
    if(argc >= 3){
        input_file = argv[2];
    }

    //Fallbacks
    vector<string> grammar_candidates;
    grammar_candidates.push_back(grammar_file);
    grammar_candidates.push_back("../input/grammar.txt");
    grammar_candidates.push_back("../input/grammar_1.txt");
    grammar_candidates.push_back("../input/grammar_2.txt");
    grammar_file = first_existing_file(grammar_candidates);

    vector<string> input_candidates;
    input_candidates.push_back(input_file);
    input_candidates.push_back("../input/input_string.txt");
    input_candidates.push_back("../input/string.txt");
    input_candidates.push_back("../input/input.txt");
    input_file = first_existing_file(input_candidates);

    if(grammar_file==""){
        cout<<"No grammar file found in the input folder."<<endl;
        return 0;
    }

    if(input_file==""){
        cout<<"No input string file found in the input folder."<<endl;
        return 0;
    }

    //Read grammar and input string
    string grammar_text = file_read(grammar_file);
    string input_text = file_read(input_file);

    //Extracting all input lines from file
    stringstream input_stream(input_text);
    string line;

    //Create grammar object
    grammar_class grammar(grammar_text);

    cout<<"2. Starting grammar transformation..."<<endl<<endl;
    grammar = grammar_transformation(grammar);
    cout<<"Grammar transformation completed."<<endl<<endl;

    cout<<"3. Computing First and Follow sets..."<<endl<<endl;
    grammar = first_follow_computation(grammar);
    cout<<"Set computation completed."<<endl<<endl;

    cout<<"4. Constructing LL(1) parsing table..."<<endl<<endl;
    grammar = parsing_table_computation(grammar);
    cout<<"Parsing table construction completed."<<endl<<endl;

    cout<<"5. Parsing input string..."<<endl<<endl;
    
    //Process each input line separately
    int case_number = 1;

    while(getline(input_stream, line)){
        //Skip empty lines
        if(line.size()==0){
            continue;
        }

        cout<<"Input "<<case_number<<": "<<line<<endl;

        tree_class parse_tree;
        error_handler_class error_handler;
        string parse_trace;

        bool accepted = ll1_parse_input(grammar, line, parse_tree, error_handler, parse_trace);

        //Print parsing trace
        cout << "\nParsing Trace:"<<endl<<endl;
        cout << parse_trace << endl;

        //Print result
        if(accepted==true){
            cout<<"Result: ACCEPTED"<<endl;
        }
        else{
            cout<<"Result: REJECTED"<<endl;
        }

        //Print errors (if any)
        if(error_handler.has_errors()==true){
            cout<<"\nErrors:"<<endl;
            vector<string> errors = error_handler.get_errors();
            for(string error: errors){
                cout<<error<<endl;
            }
        }

        //Writing outputs per input
        string result_text = build_result_text(accepted, error_handler);
        string tree_text = parse_tree.to_string();

        if(tree_text==""){
            tree_text = "No parse tree generated.\n";
        }

        string output_file = output_folder + "output_" + to_string(case_number) + ".txt";
        string tree_file = output_folder + "parse_tree_" + to_string(case_number) + ".txt";

        write_text_file(output_file, result_text);
        write_text_file(tree_file, tree_text);

        case_number++;

        cout<<endl;
    }

    cout<<endl;
    return 0;
}

//Helper functions
string file_read(string file){
    //Stringstream to store text
    stringstream contents;

    //Open file
    ifstream read_file(file);
    cout<<"Opening file: "<<file<<endl;

    //Check if file has been opened successfully
    if(!read_file.is_open()){
        cout<<"Error opening file: "<<file<<" does not exist."<<endl;
        exit(EXIT_FAILURE);
    }

    cout<<endl;

    //Read text in file
    cout<<"1. Reading file..."<<endl;
    contents<<read_file.rdbuf();
    cout<<"File read successfully."<<endl<<endl;

    //Close file
    read_file.close();

    return contents.str();
}

void write_text_file(string file, string text){
    ofstream output_file(file);
    if(!output_file.is_open()){
        cout<<"Error writing output file: "<<file<<endl;
        exit(EXIT_FAILURE);
    }

    output_file<<text;
    output_file.close();
}

string first_existing_file(vector<string> files){
    for(string file: files){
        ifstream check_file(file);
        if(check_file.is_open()){
            check_file.close();
            return file;
        }
    }

    return "";
}

string build_result_text(bool accepted, error_handler_class error_handler){
    string output = "";

    if(accepted==true){
        output += "Accepted\n";
    }
    else{
        output += "Rejected\n";
    }

    if(error_handler.has_errors()==true){
        output += "\nErrors:\n";
        vector<string> errors = error_handler.get_errors();
        for(string error: errors){
            output += error + "\n";
        }
    }
    else{
        output += "\nNo errors.\n";
    }

    return output;
}