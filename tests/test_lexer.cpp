#include <gtest/gtest.h>
#include "Lexer.h"

TEST(LexerTest, FindsStrcpy) {
    auto toks = Lexer::tokenize("strcpy(a, b);");
    bool found = false;
    for (auto& t : toks) if (t.text == "strcpy") found = true;
    EXPECT_TRUE(found);
}

TEST(LexerTest, IgnoresComments) {
    auto toks = Lexer::tokenize("// strcpy\nint x;");
    int count = 0;
    for (auto& t : toks) if (t.text == "strcpy") count++;
    EXPECT_EQ(count, 0);
}