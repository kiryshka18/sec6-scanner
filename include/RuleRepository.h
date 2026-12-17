#pragma once
#include <string>
#include <vector>
#include "Rule.h"

class RuleRepository {
public:
    static std::vector<Rule> loadFromFile(const std::string& path);
    static std::vector<std::string> loadSaferFunctions(const std::string& path);
};
