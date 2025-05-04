//
// This file contains member variables and functions declarations for the CommandPrompt class
//

#pragma once

#include <iostream>
#include <map>
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"
#include "AbstractCommand.h"

class CommandPrompt {
public:
    CommandPrompt();
    void setFileSystem(AbstractFileSystem*);
    void setFileFactory(AbstractFileFactory*);
    int addCommand(std::string, AbstractCommand*);
    int run();
    ~CommandPrompt();
protected:
    void listCommands();
    std::string prompt();
private:
    std::map<std::string, AbstractCommand *> commands;
    AbstractFileSystem * system;
    AbstractFileFactory * factory;
};
