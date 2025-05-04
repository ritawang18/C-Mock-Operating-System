#pragma once

#include "MacroCommand.h"
#include <vector>
#include <string>

class TouchCatDsParsingStrategy : public AbstractParsingStrategy {
public:
    TouchCatDsParsingStrategy()=default;
    std::vector<std::string> parse(std::string input) override;
    virtual ~TouchCatDsParsingStrategy() = default;

};