#include <gtest/gtest.h>

#include <cstdint>

#include "harness/Answer.h"

using namespace aoc;

TEST(Answer_Tests, BuildsFromIntegers) {
  EXPECT_EQ(Answer(42).str(), "42");
  EXPECT_EQ(Answer(-7LL).str(), "-7");
  EXPECT_EQ(Answer(std::uint64_t{18446744073709551615ULL}).str(), "18446744073709551615");
}

TEST(Answer_Tests, BuildsFromStrings) {
  EXPECT_EQ(Answer("abc").str(), "abc");
  EXPECT_EQ(Answer(std::string("xyz")).str(), "xyz");
}

TEST(Answer_Tests, ComparesAgainstPlainValues) {
  const auto partAnswer = [] -> Answer { return 1234; };
  EXPECT_EQ(partAnswer(), 1234);
  EXPECT_EQ(partAnswer(), "1234");
  EXPECT_NE(partAnswer(), 1235);
}
