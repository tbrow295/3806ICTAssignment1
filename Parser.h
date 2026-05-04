#pragma once
#include <string>
#include <vector>
#include "Logic.h"

class Parser
{
    private:
        std::vector<std::string> tokenize(const std::string &input);
        int pos;
        std::vector<std::string> tokens;
        Formula parseFormula();
        Formula parseImplication();
        Formula parseOr();
        Formula parseAnd();
        Formula parseNot();
        Formula parseItems();
    public:
        Formula parse(const std::string &input);

};