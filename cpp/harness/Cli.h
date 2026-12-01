#pragma once

#include <chrono>
#include <expected>
#include <optional>
#include <ostream>
#include <span>
#include <string>
#include <string_view>

namespace aoc {

  constexpr int kFirstDay = 1;
  constexpr int kLastDay = 12;

  struct Options {
    std::optional<int> day;  // unset: highest registered Day
    std::optional<int> part; // unset: both parts
    bool example = false;
    bool all = false;
    bool help = false;
  };

  /// Parses arguments (excluding the program name). The error is a one-line message.
  std::expected<Options, std::string> parseArgs(std::span<const std::string_view> args);

  std::string usage();

  /// Human-friendly duration: "412 ns", "38 µs", "1.24 ms", "2.31 s".
  std::string formatDuration(std::chrono::nanoseconds duration);

  /// Runs the selected Day(s) and Part(s). Returns the process exit code.
  int run(const Options &options, std::ostream &out, std::ostream &err);

} // namespace aoc
