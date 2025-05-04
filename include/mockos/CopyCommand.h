//
// This file contains member variables and functions declarations for the CopyCommand class
//

#pragma once
#include "AbstractCommand.h"
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"


class CopyCommand : public AbstractCommand{
public:
    CopyCommand(AbstractFileSystem *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
};