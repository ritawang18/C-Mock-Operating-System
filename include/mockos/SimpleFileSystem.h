//
// This file contains variables and  member functions declarations for the SimpleFileSystem class
//

#pragma once
#include "AbstractFileSystem.h"
#include <string>
#include <set>
#include <vector>
#include <iostream>
#include <map>
#include "AbstractFile.h"

class SimpleFileSystem : public AbstractFileSystem {
private:
    std::map<std::string, AbstractFile*> files;
    std::set <AbstractFile*> openFiles;

public:
    int addFile(std::string, AbstractFile *) override;
    int deleteFile(std::string) override;
    AbstractFile * openFile(std::string) override;
    int closeFile(AbstractFile *) override;
    std::set<std::string> getFileNames() override;
    ~SimpleFileSystem() override;
};
