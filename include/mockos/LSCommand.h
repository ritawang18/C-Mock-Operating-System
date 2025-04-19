#pragma once
#include "AbstractCommand.h"
#include "AbstractFileSystem.h"


class LSCommand : public AbstractCommand{
public:
    LSCommand(AbstractFileSystem *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
};