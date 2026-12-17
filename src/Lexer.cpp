#include "Lexer.h"
#include <cctype>
std::vector<Token> Lexer::tokenize(const std::string& src) {
    std::vector<Token> out;
    int line = 1, col = 1;
    size_t i = 0, n = src.size();

    auto advance = [&](char c) {
        if (c == '\n') { ++line; col = 1; }
        else { ++col; }
    };

    while (i < n) {
        char c = src[i];

        if (c == '/' && i + 1 < n && src[i + 1] == '/') {
            while (i < n && src[i] != '\n') { advance(src[i]); ++i; }
            continue;
        }

        if (c == '/' && i + 1 < n && src[i + 1] == '*') {
            advance(src[i]); advance(src[i + 1]); i += 2;
            while (i + 1 < n && !(src[i] == '*' && src[i + 1] == '/')) {
                advance(src[i]); ++i;
            }
            if (i + 1 < n) { advance(src[i]); advance(src[i + 1]); i += 2; }
            continue;
        }

        if (c == '"') {
            advance(c); ++i;
            while (i < n && src[i] != '"') {
                if (src[i] == '\\' && i + 1 < n) { advance(src[i]); ++i; }
                advance(src[i]); ++i;
            }
            if (i < n) { advance(src[i]); ++i; }
            continue;
        }

        if (c == '\'') {
            advance(c); ++i;
            while (i < n && src[i] != '\'') {
                if (src[i] == '\\' && i + 1 < n) { advance(src[i]); ++i; }
                advance(src[i]); ++i;
            }
            if (i < n) { advance(src[i]); ++i; }
            continue;
        }

        if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
            int sl = line, sc = col;
            std::string tok;
            while (i < n && (std::isalnum(static_cast<unsigned char>(src[i])) || src[i] == '_')) {
                tok += src[i]; advance(src[i]); ++i;
            }
            out.push_back({tok, sl, sc});
            continue;
        }

        if (c == '(' || c == ')' || c == ';' || c == '{' || c == '}') {
            out.push_back({std::string(1, c), line, col});
            advance(c); ++i;
            continue;
        }

        advance(c); ++i;
    }
    return out;
}