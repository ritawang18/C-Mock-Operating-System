//
// This file contains member variables and functions declarations for the BasicDisplayVisitor class
//

#pragma once
#include "AbstractCommand.h"
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"


class CatCommand : public AbstractCommand{
public:
    CatCommand(AbstractFileSystem *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
    AbstractFileFactory * factory;
};