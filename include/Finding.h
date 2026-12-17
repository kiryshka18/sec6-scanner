#pragma once
#include <string>

struct Finding {
    std::string ruleId;
    std::string severity;
    std::string cwe;
    std::string file;
    int line = 0;
    int column = 0;
    std::string message;
    std::string context;
    std::string safeAlternative;
};
