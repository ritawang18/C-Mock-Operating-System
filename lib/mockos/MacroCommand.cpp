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
    AbstractParsingStrategy * strategy = this->strategy;
    vector<string> parseresult=strategy->parse(input);

    bool iferro=false;
    int result;
    for (int i=0;i<parseresult.size();i++) {
        result=commands[i]->execute(parseresult[i]);
        if (result!=success) {
            iferro=true;
        }
    }
    if (iferro) {
        return parse_error;
    }else {
        return success;
    }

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

