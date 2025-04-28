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