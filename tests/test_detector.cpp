#include <gtest/gtest.h>
#include "FunctionCallDetector.h"

TEST(DetectorTest, FindsUnsafeFunction) {
    std::vector<Rule> rules = {
        {"SEC6-001", "strcpy", "high", "CWE-120", "strcpy_s", "msg"}
    };
    std::vector<std::string> lines = {"strcpy(a, b);"};
    
    FunctionCallDetector detector;
    auto res = detector.scan("test.cpp", lines, rules, {});
    
    ASSERT_EQ(res.size(), 1);
    EXPECT_EQ(res[0].ruleId, "SEC6-001");
    EXPECT_EQ(res[0].safeAlternative, "strcpy_s");
}

TEST(DetectorTest, FindsSafeFunction) {
    std::vector<std::string> lines = {
        "char buffer[10];",
        "snprintf(buffer, 10, \"%s\", src);",
        "snprintf(buffer, sizeof(buffer), \"%s\", src);",
        "strcpy_s(buffer, 10, src);",
        "strcpy_s(buffer, sizeof(buffer), src);",
        "fgets(buffer, 10, stdin);",
        "fgets(buffer, sizeof(buffer), stdin);"
    };

    FunctionCallDetector detector;
    auto res = detector.scan("test.cpp", lines, {}, {"strcpy_s", "snprintf", "fgets"});

    ASSERT_EQ(res.size(), 6);
    for (size_t i = 0; i < res.size(); i += 2) {
        EXPECT_EQ(res[i].line, i + 2);
        EXPECT_EQ(res[i].ruleId, "SAFE-WARN");
        EXPECT_EQ(res[i].severity, "medium");

        EXPECT_EQ(res[i + 1].line, i + 3);
        EXPECT_EQ(res[i + 1].ruleId, "SAFE-REVIEW");
        EXPECT_EQ(res[i + 1].severity, "info");
    }
}
