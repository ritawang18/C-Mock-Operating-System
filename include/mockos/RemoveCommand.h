//
// This file contains member variables and functions declarations for the RemoveCommand class
//

#pragma once
#include "AbstractCommand.h"
#include "AbstractFileSystem.h"


class RemoveCommand : public AbstractCommand{
public:
    RemoveCommand(AbstractFileSystem *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
};