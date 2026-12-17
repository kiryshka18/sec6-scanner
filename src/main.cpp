#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <exception>

#include "RuleRepository.h"
#include "FileWalker.h"
#include "FunctionCallDetector.h"
#include "Reporter.h"

static void printUsage() {
    std::cout <<
        "Usage: sec6-scanner --path <dir> [options]\n"
        "Options:\n"
        "  --path <dir>             путь для сканирования (обязательно)\n"
        "  --rules <file>           JSON с правилами (default: rules/default_rules.json)\n"
        "  --output <file>          отчёт JSON (default: report.json)\n"
        "  --exclude <substr>       исключить пути, содержащие подстроку\n";
}

int main(int argc, char** argv) {
    std::string path;
    std::string rulesPath = "rules/default_rules.json";
    std::string output = "report.json";
    std::vector<std::string> excludes = {"build/", "third_party/", ".git/"};

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--path" && i + 1 < argc)         path = argv[++i];
        else if (a == "--rules" && i + 1 < argc)   rulesPath = argv[++i];
        else if (a == "--output" && i + 1 < argc)  output = argv[++i];
        else if (a == "--exclude" && i + 1 < argc) excludes.push_back(argv[++i]);
        else if (a == "-h" || a == "--help")       { printUsage(); return 0; }
        else {
            std::cerr << "Недопустимый параметр или отсутствует значение: " << a << "\n";
            return 2;
        }
    }

    if (path.empty()) {
        printUsage();
        return 2;
    }

    try {
        auto rules = RuleRepository::loadFromFile(rulesPath);
        auto saferFuncs = RuleRepository::loadSaferFunctions(rulesPath);
        auto files = FileWalker::collect(path, {".c", ".cpp", ".h", ".hpp"}, excludes);

        FunctionCallDetector detector;
        std::vector<Finding> all;

        for (const auto& f : files) {
            std::ifstream in(f);
            if (!in) {
                std::cerr << "Warning: cannot open " << f << "\n";
                continue;
            }
            std::vector<std::string> lines;
            std::string l;
            while (std::getline(in, l)) lines.push_back(l);

            auto fs = detector.scan(f.string(), lines, rules,saferFuncs);
            all.insert(all.end(), fs.begin(), fs.end());
        }

        Reporter::toJson(all, output);

        std::cout << "Scanned files: " << files.size() << "\n";
        std::cout << "Findings: " << all.size() << "\n";
        std::cout << "Report saved to: " << output << "\n";

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 2;
    }
}