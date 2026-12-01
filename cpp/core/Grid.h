//
// Created by Jamie Briggs on 06/12/2024.
//

#ifndef GRID_H
#define GRID_H

#include <string>
#include <vector>

#include "Pair.h"

namespace aoc::core {

  template <typename T>
  class Grid {
    // Wrapped so Grid<bool> doesn't hit the std::vector<bool> specialisation,
    // which can't hand out a bool&.
    struct Cell {
      T value;
    };
    std::vector<Cell> cells;

  protected:
    virtual T convertToObject(char c, int x, int y) = 0;
    int verticalLength = 0;
    int horizontalLength = 0;
    [[nodiscard]] bool isPairValid(const Pair &pair) const {
      return pair.x >= 0 && pair.y >= 0 && pair.x < getHorizontalLength() && pair.y < getVerticalLength();
    }

  public:
    virtual ~Grid() = default;

    void init(const std::vector<std::string> &rawRows) {
      verticalLength = static_cast<int>(rawRows.size());
      horizontalLength = rawRows.empty() ? 0 : static_cast<int>(rawRows[0].size());
      cells.clear();
      cells.reserve(static_cast<std::size_t>(verticalLength) * horizontalLength);
      for (int y = 0; y < verticalLength; ++y) {
        for (int x = 0; x < horizontalLength; ++x) {
          cells.push_back(Cell{convertToObject(rawRows[y][x], x, y)});
        }
      }
    }

    [[nodiscard]] int getVerticalLength() const { return verticalLength; }
    [[nodiscard]] int getHorizontalLength() const { return horizontalLength; }

    // 2D access in (x, y) = (column, row) order
    T &operator()(int x, int y) { return cells[static_cast<std::size_t>(y) * horizontalLength + x].value; }
    const T &operator()(int x, int y) const {
      return cells[static_cast<std::size_t>(y) * horizontalLength + x].value;
    }
  };

} // namespace aoc::core

#endif // GRID_H
