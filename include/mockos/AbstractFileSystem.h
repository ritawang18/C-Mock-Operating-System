//
// This file contains member functions declarations for the AbstractFileSystem interface
//

#pragma once
#include <mockos/AbstractFile.h>
#include <string>
#include <vector>
#include <iostream>
#include <set>

class AbstractFileSystem {
public:
    virtual int addFile(std::string, AbstractFile *)=0;
    virtual int deleteFile(std::string)=0;
    virtual AbstractFile * openFile(std::string)=0;
    virtual int closeFile(AbstractFile *)=0;
    virtual ~AbstractFileSystem() = default;
    virtual std::set<std::string> getFileNames()=0;
};