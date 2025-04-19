#pragma once

#include "AbstractFileFactory.h"
#include "enum.h"

class SimpleFileFactory: public AbstractFileFactory
{
    public:
        AbstractFile* createFile(std::string name) override;
};