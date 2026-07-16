#ifndef SLR_PARSER_H
#define SLR_PARSER_H

//Libraries
#include <string>
#include <vector>

//File headers
#include "parsing_table.h"

using namespace std;

//Function prototypes
vector<vector<lr0_item_class>> slr_build_items(grammar_class grammar, string &output_text);
parsing_table_class slr_parsing_table(grammar_class grammar, vector<vector<lr0_item_class>> states);
bool slr_parse_input(grammar_class grammar, parsing_table_class table, string input_string,
                     tree_class &parse_tree, error_handler_class &error_handler, string &trace);

#endif
