#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace aoc {

  /// Either a Puzzle Input or an Example Input, as handed to a Day.
  class Input {
    std::vector<std::string> lines_;

  public:
    explicit Input(std::vector<std::string> lines);

    /// Builds an Input from text. A single leading newline is dropped so a raw string
    /// literal can start on the line after `R"(`. Trailing '\r' is stripped from lines.
    static Input fromString(std::string_view text);

    /// Every line, without line terminators.
    [[nodiscard]] const std::vector<std::string> &lines() const { return lines_; }

    /// Groups of consecutive lines separated by one or more blank lines.
    [[nodiscard]] std::vector<std::vector<std::string>> blocks() const;

    /// The whole Input joined with '\n' (no trailing newline).
    [[nodiscard]] std::string text() const;
  };

} // namespace aoc
