//
// This file contains variables and member functions declarations for the TextFile class
//

#pragma once

#include <string>
#include <vector>
#include "AbstractFile.h"

class TextFile: public AbstractFile {
private:
    std::vector<char> content;
    std::string fileName;
public:
    TextFile(std::string fileName);
    unsigned int getSize() override;
    std::string getName() override;
    int write(std::vector<char>) override;
    int append(std::vector<char>) override;
    std::vector<char> read() override;
    void accept(AbstractFileVisitor*) override;
    AbstractFile* clone(std::string) override;

};

