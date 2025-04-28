#pragma once
#include "AbstractCommand.h"
#include "AbstractFileSystem.h"
#include "AbstractParsingStrategy.h"
#include <vector>


class MarcoCommand : public AbstractCommand{
public:
    MarcoCommand(std::vector<AbstractCommand> commands, AbstractParsingStrategy * strategy);
    int execute(std::string) override;
    void displayInfo() override;
    void addCommand(AbstractCommand *);
    void setParseStrategy(AbstractParsingStrategy *);

private:
    std::vector<AbstractCommand> commands;
    AbstractParsingStrategy * strategy;
    //AbstractFileSystem * system;
};