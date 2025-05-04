//
// This file contains member functions declarations for the AbstractCommand interface
//

#pragma once

#include <iostream>

class AbstractCommand {
public:
    virtual int execute(std::string)=0;
    virtual void displayInfo()=0;
    virtual ~AbstractCommand()=default;
private:
};