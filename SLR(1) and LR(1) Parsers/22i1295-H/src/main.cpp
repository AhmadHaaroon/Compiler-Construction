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
#include "items.cpp"
#include "parsing_table.cpp"
#include "slr_parser.cpp"
#include "lr1_parser.cpp"

using namespace std;

//Function prototypes
string file_read(string);
void write_text_file(string, string);
string first_existing_file(vector<string>);
vector<string> display_terminal_list(grammar_class);
vector<string> display_non_terminal_list(grammar_class);
string safe_tree_text(tree_class &);

//Main function
int main(int argc, char* argv[]){
    //Read the grammar and the input string from the input folder
    string grammar_file = "../input/grammar2.txt";
    string input_file = "../input/input_valid.txt";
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
    grammar_candidates.push_back("../input/grammar2.txt");
    grammar_candidates.push_back("../input/grammar1.txt");
    grammar_candidates.push_back("../input/grammar3.txt");
    grammar_candidates.push_back("../input/grammar_with_conflict.txt");
    grammar_file = first_existing_file(grammar_candidates);

    vector<string> input_candidates;
    input_candidates.push_back(input_file);
    input_candidates.push_back("../input/input_valid.txt");
    input_candidates.push_back("../input/input_invalid.txt");
    input_file = first_existing_file(input_candidates);

    if(grammar_file == ""){
        cout << "No grammar file found in the input folder." << endl;
        return 0;
    }

    if(input_file == ""){
        cout << "No input string file found in the input folder." << endl;
        return 0;
    }

    //Read grammar and input string
    string grammar_text = file_read(grammar_file);
    string input_text = file_read(input_file);

    //Extracting all input lines from file
    stringstream input_stream(input_text);
    string line;

    //Create grammar object and augment it
    grammar_class grammar(grammar_text);

    cout << "2. Augmenting grammar..." << endl << endl;
    grammar = grammar_augment(grammar);
    cout << "Augmented grammar:" << endl << grammar.output_grammar() << endl;

    cout << "3. Computing First and Follow sets..." << endl << endl;
    grammar = first_follow_computation(grammar);
    cout << "Set computation completed." << endl << endl;

    //Build item sets and parsing tables for both SLR(1) and LR(1)
    string slr_items_text;
    vector<vector<lr0_item_class>> slr_states = slr_build_items(grammar, slr_items_text);
    parsing_table_class slr_table = slr_parsing_table(grammar, slr_states);

    string lr1_items_text;
    vector<vector<lr1_item_class>> lr1_states = lr1_build_items(grammar, lr1_items_text);
    parsing_table_class lr1_table = lr1_parsing_table(grammar, lr1_states);

    //Write item sets and parsing tables to output files
    write_text_file(output_folder + "augmented_grammar.txt", grammar.output_grammar());
    write_text_file(output_folder + "slr_items.txt", slr_items_text);
    write_text_file(output_folder + "slr_parsing_table.txt",
                    slr_table.table_to_string(display_terminal_list(grammar), display_non_terminal_list(grammar)));
    write_text_file(output_folder + "lr1_items.txt", lr1_items_text);
    write_text_file(output_folder + "lr1_parsing_table.txt",
                    lr1_table.table_to_string(display_terminal_list(grammar), display_non_terminal_list(grammar)));

    //Parse each input line with both parsers
    string slr_trace_text = "", lr1_trace_text = "", parse_trees_text = "";
    int case_number = 1;
    int slr_accepted = 0, lr1_accepted = 0;

    while(getline(input_stream, line)){
        //Skip empty lines
        if(space_trimmer(line) == ""){
            continue;
        }

        tree_class slr_tree;
        error_handler_class slr_errors;
        string slr_trace;

        tree_class lr1_tree;
        error_handler_class lr1_errors;
        string lr1_trace;

        bool slr_ok = slr_parse_input(grammar, slr_table, line, slr_tree, slr_errors, slr_trace);
        bool lr1_ok = lr1_parse_input(grammar, lr1_table, line, lr1_tree, lr1_errors, lr1_trace);

        if(slr_ok){
            slr_accepted++;
        }
        if(lr1_ok){
            lr1_accepted++;
        }

        //Accumulate trace text per parser
        slr_trace_text += "Input " + to_string(case_number) + ": " + line + "\n"
                        + slr_trace + "\nResult: " + (slr_ok ? "ACCEPTED" : "REJECTED") + "\n\n";

        lr1_trace_text += "Input " + to_string(case_number) + ": " + line + "\n"
                        + lr1_trace + "\nResult: " + (lr1_ok ? "ACCEPTED" : "REJECTED") + "\n\n";

        //Accumulate parse tree text for both parsers
        parse_trees_text += "Input " + to_string(case_number) + ": " + line + "\n"
                          + "SLR(1) Parse Tree:\n"
                          + (slr_ok ? safe_tree_text(slr_tree) : string("No parse tree generated.\n"))
                          + "\nLR(1) Parse Tree:\n"
                          + (lr1_ok ? safe_tree_text(lr1_tree) : string("No parse tree generated.\n"))
                          + "\n----------------------------------------\n\n";

        case_number++;
    }

    //Write parsing traces and parse trees to output files
    write_text_file(output_folder + "slr_trace.txt", slr_trace_text);
    write_text_file(output_folder + "lr1_trace.txt", lr1_trace_text);
    write_text_file(output_folder + "parse_trees.txt", parse_trees_text);

    //Write the comparison summary
    string comparison_text = "";
    comparison_text += "SLR(1) States: " + to_string(slr_states.size()) + "\n";
    comparison_text += "LR(1) States: " + to_string(lr1_states.size()) + "\n\n";
    comparison_text += "SLR(1) Conflicts: " + to_string(slr_table.get_conflicts().size()) + "\n";
    comparison_text += "LR(1) Conflicts: " + to_string(lr1_table.get_conflicts().size()) + "\n\n";
    comparison_text += "SLR(1) Accepted Strings: " + to_string(slr_accepted) + "\n";
    comparison_text += "LR(1) Accepted Strings: " + to_string(lr1_accepted) + "\n";
    write_text_file(output_folder + "comparison.txt", comparison_text);

    cout << "Output files written to: " << output_folder << endl;
    cout << "Done." << endl;
    cout << endl;

    return 0;
}

//Helper functions
string file_read(string file){
    //Stringstream to store text
    stringstream contents;

    //Open file
    ifstream read_file(file);
    cout << "Opening file: " << file << endl;

    //Check if file has been opened successfully
    if(!read_file.is_open()){
        cout << "Error opening file: " << file << " does not exist." << endl;
        exit(EXIT_FAILURE);
    }

    cout << endl;

    //Read text in file
    cout << "1. Reading file..." << endl;
    contents << read_file.rdbuf();
    cout << "File read successfully." << endl << endl;

    //Close file
    read_file.close();

    return contents.str();
}

void write_text_file(string file, string text){
    ofstream output_file(file);
    if(!output_file.is_open()){
        cout << "Error writing output file: " << file << endl;
        exit(EXIT_FAILURE);
    }

    output_file << text;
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

//Returns the terminal list used for displaying the parsing table
vector<string> display_terminal_list(grammar_class grammar){
    vector<string> terminals = grammar_terminals(grammar);
    if(find(terminals.begin(), terminals.end(), "$") == terminals.end()){
        terminals.push_back("$");
    }
    sort(terminals.begin(), terminals.end());
    return terminals;
}

//Returns the non-terminal list used for displaying the parsing table (excluding augmented start)
vector<string> display_non_terminal_list(grammar_class grammar){
    vector<string> non_terminals = grammar_non_terminals(grammar);
    vector<string> display;
    string augmented = grammar.get_rules()[0].get_head();
    for(string nt: non_terminals){
        if(nt != augmented){
            display.push_back(nt);
        }
    }
    return display;
}

//Returns the parse tree as a string, or a fallback message if the tree is empty
string safe_tree_text(tree_class &tree){
    string text = tree.to_string();
    if(text == ""){
        text = "No parse tree generated.\n";
    }
    return text;
}
