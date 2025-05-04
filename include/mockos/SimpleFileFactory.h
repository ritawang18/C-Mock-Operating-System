//
// This file contains member functions declarations for the SimpleFileFactory class (creates files for factory pattern)
//

#pragma once

#include "AbstractFileFactory.h"
#include "enum.h"

class SimpleFileFactory: public AbstractFileFactory
{
    public:
        AbstractFile* createFile(std::string name) override;
};