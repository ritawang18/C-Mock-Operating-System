//
// This file contains member functions declarations for the RenameParsingStrategy class
//

#pragma once

#include "MacroCommand.h"
#include <vector>
#include <string>

class RenameParsingStrategy : public AbstractParsingStrategy{
public:
    RenameParsingStrategy()=default;
    std::vector<std::string> parse(std::string input) override;
    virtual ~RenameParsingStrategy() = default;

};