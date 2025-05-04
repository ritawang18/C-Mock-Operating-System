//
// This file contains member variables and functions declarations for the MacroCommand class (composition of commands)
//

#pragma once
#include "AbstractCommand.h"
#include "AbstractFileSystem.h"
#include "AbstractParsingStrategy.h"
#include <vector>


class MacroCommand : public AbstractCommand{
public:
    MacroCommand(AbstractFileSystem * system);
    int execute(std::string) override;
    void displayInfo() override;
    void addCommand(AbstractCommand *);
    void setParseStrategy(AbstractParsingStrategy *);
    ~MacroCommand() override;
private:
    std::vector<AbstractCommand *> commands;
    AbstractParsingStrategy * strategy;
    AbstractFileSystem * system;
    //AbstractFileSystem * system;
};