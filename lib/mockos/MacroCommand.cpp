#include "mockos/MacroCommand.h"
#include "mockos/enum.h"
#include <iomanip>


#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/enum.h"

using namespace std;

MarcoCommand::MarcoCommand(std::vector<AbstractCommand> commands, AbstractParsingStrategy * strategy): commands(commands), strategy(strategy) {
}

int MarcoCommand::execute(std::string input) {
    AbstractParsingStrategy * strategy = this->strategy;
    vector<string> parseresult=strategy->parse(input);

    bool iferro=false;
    int result;
    for (int i=0;i<parseresult.size();i++) {
        result=commands[i].execute(parseresult[i]);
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

void MarcoCommand::addCommand(AbstractCommand * command) {
    commands.push_back(*command);
}

void MarcoCommand::setParseStrategy(AbstractParsingStrategy * input_strategy) {
    strategy=input_strategy;
}
