#include "FunctionCallDetector.h"
#include "Lexer.h"
#include <cctype>

std::vector<Finding> FunctionCallDetector::scan(
    const std::string& file,
    const std::vector<std::string>& lines,
    const std::vector<Rule>& rules,
    const std::vector<std::string>& saferFunctions) const {

    std::string src;
    for (const auto& l : lines) { src += l; src += '\n'; }

    auto toks = Lexer::tokenize(src);
    std::vector<Finding> res;

    for (size_t i = 0; i + 1 < toks.size(); ++i) {
        if (i > 0 && (toks[i - 1].text == "." || toks[i - 1].text == "->")) {
            continue;
        }
        for (const auto& r : rules) {
            if (toks[i].text == r.vulnerable && toks[i + 1].text == "(") {
                Finding f;
                f.ruleId = r.id;
                f.severity = r.severity;
                f.cwe = r.cwe;
                f.file = file;
                f.line = toks[i].line;
                f.column = toks[i].column;
                f.message = r.message;
                f.safeAlternative = r.safeAlternative;
                
                if (toks[i].line >= 1 && static_cast<size_t>(toks[i].line) <= lines.size())
                    f.context = lines[toks[i].line - 1]; 
                res.push_back(f);
            }
        }
    }

    for (size_t i = 0; i + 1 < toks.size(); ++i) {
        for (const auto& sf : saferFunctions) {
            if (toks[i].text == sf && toks[i + 1].text == "(") {
                Finding f;
                f.file = file;
                f.line = toks[i].line;
                f.column = toks[i].column;
                
                std::string currentLine;
                if (toks[i].line >= 1 && static_cast<size_t>(toks[i].line) <= lines.size())
                    currentLine = lines[toks[i].line - 1];
                
                f.context = currentLine;

                if (hasNumericSizeArgument(currentLine, sf)) {
                    f.ruleId = "SAFE-WARN";
                    f.severity = "medium";
                    f.message = "Внимание: функция " + sf + " использована с числовым размером. Проверьте, хватит ли места в буфере.";
                } else {
                    f.ruleId = "SAFE-REVIEW";
                    f.severity = "info";
                    f.message = "Используется безопасная альтернатива: " + sf + ". Безопасность использования не подтверждена";
                }
                
                res.push_back(f);
            }
        }
    }
    
    return res;
}

bool FunctionCallDetector::hasNumericSizeArgument(const std::string& code, const std::string& funcName) const {
    size_t position = 0;
    while ((position = code.find(funcName, position)) != std::string::npos) {
        if (position > 0 && (isalnum(code[position - 1]) || code[position - 1] == '_')) {
            position += funcName.size();
            continue;
        }

        size_t openParen = position + funcName.size();
        while (openParen < code.size() && isspace(code[openParen])) openParen++;
        if (openParen >= code.size() || code[openParen] != '(') {
            position += funcName.size();
            continue;
        }

        size_t comma = code.find(',', openParen + 1);
        if (comma == std::string::npos) return false;

        size_t comma2 = code.find(',', comma + 1);
        if (comma2 == std::string::npos) return false;

        std::string sizeArg = code.substr(comma + 1, comma2 - comma - 1);
        sizeArg.erase(0, sizeArg.find_first_not_of(" \t"));
        sizeArg.erase(sizeArg.find_last_not_of(" \t") + 1);

        if (!sizeArg.empty() && isdigit(sizeArg[0])) {
            return true;
        }

        position = openParen + 1;
    }
    return false;
}