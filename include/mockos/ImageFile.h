#pragma once
#include "AbstractFile.h"
#include <string>
#include <vector>
#include <iostream>

class ImageFile : public AbstractFile{
private:
    std::vector<char> content;
    std::string fileName;
    char size;
public:
    ImageFile(std::string name);
    unsigned int getSize();
    std::string getName();
    int write(std::vector<char>);
    int append(std::vector<char> content);
    std::vector<char> read();
    void accept(AbstractFileVisitor*);
};
