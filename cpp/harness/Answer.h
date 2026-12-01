#pragma once

#include <concepts>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

namespace aoc {

  /// The value a Part produces, as it would be submitted to adventofcode.com.
  /// Implicitly built from any integer or string, so a Part can `return total;`
  /// and a test can `EXPECT_EQ(day.partOne(input), 42)`.
  class Answer {
    std::string value_;

  public:
    Answer() = default;

    template <std::integral T>
      requires(!std::same_as<T, bool> && !std::same_as<T, char>)
    Answer(T value) : value_(std::to_string(value)) {} // NOLINT(google-explicit-constructor)

    Answer(std::string value) : value_(std::move(value)) {} // NOLINT(google-explicit-constructor)
    Answer(std::string_view value) : value_(value) {}       // NOLINT(google-explicit-constructor)
    Answer(const char *value) : value_(value) {}            // NOLINT(google-explicit-constructor)

    [[nodiscard]] const std::string &str() const { return value_; }

    friend bool operator==(const Answer &, const Answer &) = default;
    friend std::ostream &operator<<(std::ostream &os, const Answer &answer) { return os << answer.value_; }
  };

} // namespace aoc
