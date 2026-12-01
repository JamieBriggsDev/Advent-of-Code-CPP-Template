#include <gtest/gtest.h>

#include <unordered_set>

#include "core/Grid.h"
#include "core/HashConfig.h"
#include "core/Pair.h"

using namespace aoc::core;

TEST(Hash_Tests, PairHashUsesFullLongLongRange) {
  // Values that differ only above 32 bits must not collide.
  const Pair low(1, 1);
  const Pair high(1 + (1LL << 32), 1);
  EXPECT_NE(std::hash<Pair>{}(low), std::hash<Pair>{}(high));
}

TEST(Hash_Tests, PairHashIsOrderSensitive) {
  EXPECT_NE(std::hash<Pair>{}(Pair(1, 2)), std::hash<Pair>{}(Pair(2, 1)));
}

TEST(Hash_Tests, PairOfPairsHashIsOrderSensitive) {
  using Edge = std::pair<Pair, Pair>;
  const Edge forward{Pair(0, 0), Pair(3, 4)};
  const Edge backward{Pair(3, 4), Pair(0, 0)};
  EXPECT_NE(std::hash<Edge>{}(forward), std::hash<Edge>{}(backward));
}

TEST(Hash_Tests, PairsWorkInUnorderedSet) {
  std::unordered_set<Pair> seen{Pair(1, 2), Pair(2, 1), Pair(1, 2)};
  EXPECT_EQ(seen.size(), 2);
}

namespace {
  class CharGrid final : public Grid<char> {
  protected:
    char convertToObject(char c, int, int) override { return c; }
  };

  class WallGrid final : public Grid<bool> {
  protected:
    bool convertToObject(char c, int, int) override { return c == '#'; }
  };
} // namespace

TEST(Grid_Tests, ReadsCellsInXYOrder) {
  CharGrid grid;
  grid.init({"abc", "def"});
  EXPECT_EQ(grid.getHorizontalLength(), 3);
  EXPECT_EQ(grid.getVerticalLength(), 2);
  EXPECT_EQ(grid(0, 0), 'a');
  EXPECT_EQ(grid(2, 0), 'c');
  EXPECT_EQ(grid(1, 1), 'e');
}

TEST(Grid_Tests, CellsAreWritable) {
  CharGrid grid;
  grid.init({"..", ".."});
  grid(1, 0) = '#';
  EXPECT_EQ(grid(1, 0), '#');
}

TEST(Grid_Tests, BoolGridCellsAreWritable) {
  WallGrid grid;
  grid.init({".#", "#."});
  EXPECT_TRUE(grid(1, 0));
  grid(0, 0) = true;
  EXPECT_TRUE(grid(0, 0));
}
