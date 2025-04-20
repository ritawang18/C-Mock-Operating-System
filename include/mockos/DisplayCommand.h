#pragma once
#include "AbstractCommand.h"
#include "AbstractFileFactory.h"
#include "AbstractFileSystem.h"


class DisplayCommand : public AbstractCommand{
public:
     DisplayCommand(AbstractFileSystem *, AbstractFileFactory *);
    int execute(std::string) override;
    void displayInfo() override;

private:
    AbstractFileSystem * system;
    AbstractFileFactory * factory;
};