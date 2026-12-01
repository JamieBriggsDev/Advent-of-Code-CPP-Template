#pragma once

#include <functional>
#include <map>
#include <memory>
#include <vector>

#include "harness/Answer.h"
#include "harness/Input.h"

namespace aoc {

  /// The solution for one puzzle date.
  class Day {
  public:
    virtual ~Day() = default;
    virtual Answer partOne(const Input &input) = 0;
    virtual Answer partTwo(const Input &input) = 0;

    /// True when running against Example Input, for puzzles whose constants differ
    /// between the example and the Puzzle Input (e.g. grid size).
    bool exampleMode = false;
  };

  using DayFactory = std::function<std::unique_ptr<Day>()>;

  /// Every Day that has used REGISTER_DAY, keyed by day number.
  class DayRegistry {
    std::map<int, DayFactory> factories_;

  public:
    static DayRegistry &instance();

    /// Throws std::logic_error if the day number is already registered.
    bool add(int day, DayFactory factory);

    /// A fresh Day instance, or nullptr if that day isn't registered.
    [[nodiscard]] std::unique_ptr<Day> create(int day) const;

    /// Registered day numbers, ascending.
    [[nodiscard]] std::vector<int> days() const;
  };

} // namespace aoc

/// Place once at the bottom of DayNN.cpp, inside namespace aoc: REGISTER_DAY(3, Day03)
#define REGISTER_DAY(number, Type)                                                                                  \
  namespace {                                                                                                       \
    [[maybe_unused]] const bool aocRegisteredDay##number =                                                          \
        ::aoc::DayRegistry::instance().add(number, [] { return std::make_unique<Type>(); });                       \
  }
