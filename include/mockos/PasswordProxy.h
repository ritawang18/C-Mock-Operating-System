//
// This file contains member variables and functions declarations for the PasswordProxy class
//

#pragma once
#include <string>
#include "AbstractFile.h"

class PasswordProxy :public AbstractFile{
private:
    AbstractFile* file_pointer;
    std::string password;

public:
    PasswordProxy(AbstractFile*, std::string);
    std::string passwordPrompt();

    std::vector<char> read();
    int write(std::vector<char>);
    int append(std::vector<char>);
    unsigned int getSize();
    std::string getName();
    void accept(AbstractFileVisitor *);
    AbstractFile* clone(std::string name);
    ~PasswordProxy();

protected:
    bool checkPassword(std::string);
};


