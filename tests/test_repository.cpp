#include <gtest/gtest.h>
#include "RuleRepository.h"

TEST(RepositoryTest, ThrowsOnMissingFile) {
    EXPECT_THROW(RuleRepository::loadFromFile("no_such_file.json"), std::runtime_error);
}