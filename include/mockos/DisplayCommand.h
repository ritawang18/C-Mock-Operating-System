//
// This file contains member variables and functions declarations for the DisplayCommand class
//

#pragma once
#include "AbstractCommand.h"
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"


class DisplayCommand : public AbstractCommand{
public:
     DisplayCommand(AbstractFileSystem *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
};