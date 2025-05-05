//
// This file contains member functions definition for the MacroCommand class (composition of commands)
//

#include "mockos/MacroCommand.h"
#include "mockos/enum.h"
#include <vector>
#include <iomanip>


#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/enum.h"

using namespace std;

MacroCommand::MacroCommand(AbstractFileSystem* system): system(system) {
    strategy=nullptr;
}

int MacroCommand::execute(std::string input) {
    //parse the input string to a vector<string> of strategies
    vector<string> parseresult=strategy->parse(input);

    int result;
    for (int i=0;i<commands.size();i++) {
        //iterate through each command and execute the command
        result=commands[i]->execute(parseresult[i]);
        if (result!=success) {
            return parse_error;
        }
    }
    return success;
}

void MacroCommand::addCommand(AbstractCommand * command) {
    commands.push_back(command);
}

void MacroCommand::setParseStrategy(AbstractParsingStrategy * input_strategy) {
    strategy=input_strategy;
}

void MacroCommand::displayInfo() {
    cout<< "MacroCommand construct command out of exisiting commands"<<endl;
}

MacroCommand::~MacroCommand() {
    //commands are already deleted by command prompt
    delete strategy;
}


