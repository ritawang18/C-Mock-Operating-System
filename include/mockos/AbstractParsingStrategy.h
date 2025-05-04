//
// This file contains member functions declarations for the AbstractParsingStrategy interface
//

#pragma once

#include <vector>
#include <string>

class AbstractParsingStrategy {
public:
   virtual std::vector<std::string> parse(std::string input)=0;
   virtual ~AbstractParsingStrategy() = default;
};