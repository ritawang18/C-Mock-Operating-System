#pragma once

#include <vector>
#include <string>

class AbstractParsingStrategy {
public:
   virtual std::vector<string> parse(std::string input)=0;
};