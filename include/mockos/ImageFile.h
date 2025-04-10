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
    unsigned int getSize() override;
    int getImageSize();
    std::string getName() override;
    int write(std::vector<char>) override;
    int append(std::vector<char> content) override;
    std::vector<char> read() override;
    void accept(AbstractFileVisitor*) override;
};
