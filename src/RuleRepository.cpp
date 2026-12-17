#include "RuleRepository.h"
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

using nlohmann::json;

std::vector<std::string> RuleRepository::loadSaferFunctions(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open rules file: " + path);

    json j;
    try {
        in >> j;
    } catch (const json::parse_error& e) {
        throw std::runtime_error("JSON parse error");
    }

    std::vector<std::string> out;
    if (j.contains("safer_functions") && j["safer_functions"].is_array()) {
        for (const auto& f : j["safer_functions"]) {
            out.push_back(f.get<std::string>());
        }
    }
    return out;
}
std::vector<Rule> RuleRepository::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open rules file: " + path);

    json j;
    try {
        in >> j;
    } catch (const json::parse_error& e) {
        throw std::runtime_error(std::string("JSON parse error in ") + path + ": " + e.what());
    }

    if (!j.contains("rules") || !j["rules"].is_array())
        throw std::runtime_error("Rules file must contain array field 'rules'");

    std::vector<Rule> out;
    for (const auto& r : j["rules"]) {
        Rule rule;
        rule.id = r.at("id").get<std::string>();
        rule.vulnerable = r.at("vulnerable").get<std::string>();
        rule.severity = r.at("severity").get<std::string>();
        rule.cwe = r.value("cwe", std::string(""));
        rule.safeAlternative = r.value("safe_alternative", std::string(""));
        rule.message = r.value("message", std::string(""));
        out.push_back(rule);
    }
    return out;
}