//
// This file contains member functions definitions for the RenameParsingStrategy class
//

#include "mockos/RenameParsingStrategy.h"
#include <sstream>

using namespace std;

//convert the string of commands to a vector string
std::vector<std::string> RenameParsingStrategy::parse(std::string input) {
    std::vector<std::string> output;
    output.push_back(input);

    istringstream iss(input);
    string existing_file;
    string new_name;

    if (iss>>existing_file>>new_name) {
        output.push_back(existing_file);
    }

    return output;
}

