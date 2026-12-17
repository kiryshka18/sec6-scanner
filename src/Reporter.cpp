#include "Reporter.h"
#include <fstream>
#include <nlohmann/json.hpp>

using nlohmann::json;

void Reporter::toJson(const std::vector<Finding>& fs, const std::string& out) {
    json j;
    j["tool"] = "sec6-scanner";
    j["version"] = "1.0.0";
    j["findings"] = json::array();
    for (const auto& f : fs) {
        j["findings"].push_back({
            {"ruleId",   f.ruleId},
            {"severity", f.severity},
            {"cwe",      f.cwe},
            {"file",     f.file},
            {"line",     f.line},
            {"column",   f.column},
            {"message",  f.message},
            {"safeAlternative", f.safeAlternative},
            {"context",  f.context}
        });
    }
    std::ofstream o(out);
    if (!o) throw std::runtime_error("Cannot open output file: " + out);
    o << j.dump(2);
}
