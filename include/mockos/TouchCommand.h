#pragma once
#include "AbstractCommand.h"
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"


class TouchCommand : public AbstractCommand{
public:
    TouchCommand(AbstractFileSystem *, AbstractFileFactory *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
    AbstractFileFactory * factory;
};
