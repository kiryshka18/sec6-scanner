#pragma once
#include <string>
#include <vector>
#include "Finding.h"

class Reporter {
public:
    static void toJson(const std::vector<Finding>& findings, const std::string& outputPath);
};