//
// This file contains member functions declarations for the AbstractFileFactory interface
//

#pragma once

#include "AbstractFile.h"


class AbstractFileFactory
{
public:
    virtual AbstractFile* createFile(std::string) = 0;
    virtual ~AbstractFileFactory() = default;
};