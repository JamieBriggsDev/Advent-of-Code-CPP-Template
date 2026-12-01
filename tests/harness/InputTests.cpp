#include <gtest/gtest.h>

#include "harness/Input.h"
#include "harness/InputFiles.h"

using namespace aoc;

TEST(Input_Tests, SplitsIntoLines) {
  const auto input = Input::fromString("one\ntwo\nthree\n");
  EXPECT_EQ(input.lines(), (std::vector<std::string>{"one", "two", "three"}));
}

TEST(Input_Tests, KeepsLastLineWithoutTrailingNewline) {
  EXPECT_EQ(Input::fromString("a\nb").lines(), (std::vector<std::string>{"a", "b"}));
}

TEST(Input_Tests, StripsCarriageReturns) {
  EXPECT_EQ(Input::fromString("a\r\nb\r\n").lines(), (std::vector<std::string>{"a", "b"}));
}

TEST(Input_Tests, DropsOneLeadingNewlineForRawStringLiterals) {
  const auto input = Input::fromString(R"(
first
second
)");
  EXPECT_EQ(input.lines(), (std::vector<std::string>{"first", "second"}));
}

TEST(Input_Tests, SplitsIntoBlocksOnBlankLines) {
  const auto input = Input::fromString("row 1\nrow 2\n\nrow a\nrow b\n");
  const auto blocks = input.blocks();
  ASSERT_EQ(blocks.size(), 2);
  EXPECT_EQ(blocks[0], (std::vector<std::string>{"row 1", "row 2"}));
  EXPECT_EQ(blocks[1], (std::vector<std::string>{"row a", "row b"}));
}

TEST(Input_Tests, RepeatedBlankLinesDoNotCreateEmptyBlocks) {
  EXPECT_EQ(Input::fromString("a\n\n\n\nb\n").blocks().size(), 2);
}

TEST(Input_Tests, TextJoinsLines) { EXPECT_EQ(Input::fromString("a\nb\n").text(), "a\nb"); }

TEST(InputFiles_Tests, PuzzleInputPathIsZeroPadded) {
  EXPECT_EQ(puzzleInputPath(3), rootDir() / "input" / "day03.txt");
}

TEST(InputFiles_Tests, PartTwoFallsBackToSharedExample) {
  EXPECT_EQ(exampleInputPath(11, 2), rootDir() / "examples" / "day11.txt");
}

TEST(InputFiles_Tests, MissingFileThrowsInputNotFound) {
  EXPECT_THROW(loadInputFile(rootDir() / "does-not-exist.txt", "Puzzle Input"), InputNotFound);
}
