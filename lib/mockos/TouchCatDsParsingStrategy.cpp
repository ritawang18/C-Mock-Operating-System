//
// This file contains member functions definitions for the TouchCatDsParsingStrategy class
//

#include "mockos/TouchCatDsParsingStrategy.h"
#include "mockos/enum.h"
#include <vector>

using namespace std;

std::vector<std::string> TouchCatDsParsingStrategy::parse(std::string input) {
    std::vector<std::string> output;
    for (int i = 0; i < combined_command_num; ++i) { //3 represents how there are three commands—it will never be changed
        output.push_back(input); //each command only uses the file name
    }

    return output;
}

