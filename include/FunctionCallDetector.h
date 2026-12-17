#pragma once
#include <string>
#include <vector>
#include "Rule.h"
#include "Finding.h"

class FunctionCallDetector {
public:
    std::vector<Finding> scan(const std::string& file,
                              const std::vector<std::string>& lines,
                              const std::vector<Rule>& rules,
                              const std::vector<std::string>& saferFunctions) const;
private: 
    bool hasNumericSizeArgument(const std::string& code, const std::string& funcName) const;                             
};