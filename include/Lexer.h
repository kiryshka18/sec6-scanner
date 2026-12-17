#pragma once
#include <string>
#include <vector>

struct Token {
    std::string text;
    int line;
    int column;
};

class Lexer {
public:
    static std::vector<Token> tokenize(const std::string& source);
};