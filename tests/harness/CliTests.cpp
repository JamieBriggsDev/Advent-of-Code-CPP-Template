#include <gtest/gtest.h>

#include <initializer_list>

#include "harness/Cli.h"

using namespace aoc;
using namespace std::chrono_literals;

namespace {
  auto parse(std::initializer_list<std::string_view> args) {
    return parseArgs(std::span(args.begin(), args.size()));
  }
} // namespace

TEST(Cli_Tests, NoArgumentsMeansLatestDayBothParts) {
  const auto options = parse({});
  ASSERT_TRUE(options);
  EXPECT_FALSE(options->day);
  EXPECT_FALSE(options->part);
  EXPECT_FALSE(options->example);
}

TEST(Cli_Tests, ParsesDayExampleAndPart) {
  const auto options = parse({"3", "--example", "--part", "2"});
  ASSERT_TRUE(options);
  EXPECT_EQ(options->day, 3);
  EXPECT_EQ(options->part, 2);
  EXPECT_TRUE(options->example);
}

TEST(Cli_Tests, AcceptsDayFolderNames) {
  EXPECT_EQ(parse({"day07"})->day, 7);
  EXPECT_EQ(parse({"Day12"})->day, 12);
}

TEST(Cli_Tests, AcceptsShortAndEqualsForms) {
  EXPECT_EQ(parse({"-p", "1"})->part, 1);
  EXPECT_EQ(parse({"--part=2"})->part, 2);
  EXPECT_TRUE(parse({"-e"})->example);
  EXPECT_TRUE(parse({"-a"})->all);
  EXPECT_TRUE(parse({"-h"})->help);
}

TEST(Cli_Tests, PuzzleFlagIsExplicitDefault) { EXPECT_FALSE(parse({"1", "--puzzle"})->example); }

TEST(Cli_Tests, RejectsBadInput) {
  EXPECT_FALSE(parse({"0"}));
  EXPECT_FALSE(parse({"13"}));
  EXPECT_FALSE(parse({"three"}));
  EXPECT_FALSE(parse({"--part", "3"}));
  EXPECT_FALSE(parse({"--part"}));
  EXPECT_FALSE(parse({"--nope"}));
  EXPECT_FALSE(parse({"1", "2"}));
  EXPECT_FALSE(parse({"--all", "4"}));
}

TEST(Cli_Tests, FormatsDurationsWithAdaptiveUnits) {
  EXPECT_EQ(formatDuration(412ns), "412 ns");
  EXPECT_EQ(formatDuration(38'400ns), "38.4 µs");
  EXPECT_EQ(formatDuration(1'240'000ns), "1.24 ms");
  EXPECT_EQ(formatDuration(2'310'000'000ns), "2.31 s");
}
