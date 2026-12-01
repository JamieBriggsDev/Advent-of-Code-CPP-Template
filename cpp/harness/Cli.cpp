#include "harness/Cli.h"

#include <cctype>
#include <charconv>
#include <exception>
#include <format>
#include <vector>

#include "harness/Day.h"
#include "harness/InputFiles.h"

namespace aoc {

  namespace {

    std::optional<int> parseNumber(std::string_view text) {
      int value = 0;
      const auto *end = text.data() + text.size();
      const auto [ptr, ec] = std::from_chars(text.data(), end, value);
      if (text.empty() || ec != std::errc{} || ptr != end) {
        return std::nullopt;
      }
      return value;
    }

    /// Accepts "3", "03", "day03" or "Day3" (the latter lets editors pass a folder name).
    std::optional<int> parseDay(std::string_view text) {
      if (text.size() > 3 && std::tolower(static_cast<unsigned char>(text[0])) == 'd' &&
          std::tolower(static_cast<unsigned char>(text[1])) == 'a' &&
          std::tolower(static_cast<unsigned char>(text[2])) == 'y') {
        text.remove_prefix(3);
      }
      return parseNumber(text);
    }

    std::string formatScaled(double value, std::string_view unit) {
      if (value < 10) {
        return std::format("{:.2f} {}", value, unit);
      }
      if (value < 100) {
        return std::format("{:.1f} {}", value, unit);
      }
      return std::format("{:.0f} {}", value, unit);
    }

    std::string joinDays(const std::vector<int> &days) {
      std::string result;
      for (const int day: days) {
        result += result.empty() ? std::to_string(day) : ", " + std::to_string(day);
      }
      return result.empty() ? "none" : result;
    }

  } // namespace

  std::expected<Options, std::string> parseArgs(std::span<const std::string_view> args) {
    Options options;
    for (std::size_t i = 0; i < args.size(); ++i) {
      const auto arg = args[i];
      if (arg == "-h" || arg == "--help") {
        options.help = true;
      } else if (arg == "-e" || arg == "--example") {
        options.example = true;
      } else if (arg == "--puzzle") {
        options.example = false;
      } else if (arg == "-a" || arg == "--all") {
        options.all = true;
      } else if (arg == "-p" || arg == "--part" || arg.starts_with("--part=")) {
        std::string_view value;
        if (arg.starts_with("--part=")) {
          value = arg.substr(std::string_view("--part=").size());
        } else if (i + 1 < args.size()) {
          value = args[++i];
        } else {
          return std::unexpected(std::format("{} needs a value (1 or 2)", arg));
        }
        const auto part = parseNumber(value);
        if (part != 1 && part != 2) {
          return std::unexpected(std::format("part must be 1 or 2, got '{}'", value));
        }
        options.part = part;
      } else if (arg.starts_with("-")) {
        return std::unexpected(std::format("unknown option '{}'", arg));
      } else {
        const auto day = parseDay(arg);
        if (!day) {
          return std::unexpected(std::format("'{}' is not a day number", arg));
        }
        if (*day < kFirstDay || *day > kLastDay) {
          return std::unexpected(std::format("day must be {}-{}, got {}", kFirstDay, kLastDay, *day));
        }
        if (options.day) {
          return std::unexpected("only one day can be given (use --all for every day)");
        }
        options.day = day;
      }
    }
    if (options.all && options.day) {
      return std::unexpected("--all can't be combined with a day number");
    }
    return options;
  }

  std::string usage() {
    return std::format(R"(Usage: aoc [DAY] [options]

Runs Advent of Code {} solutions.

  DAY               Day number {}-{} (also accepts "day03"). Default: highest registered Day.

Options:
  -e, --example     Use Example Input (examples/dayNN.txt, or dayNN-2.txt for Part Two
                    if present) and turn on Example Mode.
      --puzzle      Use Puzzle Input (input/dayNN.txt). This is the default.
  -p, --part N      Only run Part N (1 or 2).
  -a, --all         Run every registered Day.
  -h, --help        Show this help.

Examples:
  aoc                     Latest Day, both parts, Puzzle Input
  aoc 3 --example         Day 3 against its Example Input
  aoc 3 --part 2          Day 3, Part Two only
  aoc --all               Every registered Day
)",
                       AOC_YEAR, kFirstDay, kLastDay);
  }

  std::string formatDuration(std::chrono::nanoseconds duration) {
    const auto ns = static_cast<double>(duration.count());
    if (ns < 1e3) {
      return std::format("{} ns", duration.count());
    }
    if (ns < 1e6) {
      return formatScaled(ns / 1e3, "µs");
    }
    if (ns < 1e9) {
      return formatScaled(ns / 1e6, "ms");
    }
    return formatScaled(ns / 1e9, "s");
  }

  int run(const Options &options, std::ostream &out, std::ostream &err) {
    if (options.help) {
      out << usage();
      return 0;
    }

    const auto &registry = DayRegistry::instance();
    const auto registered = registry.days();
    if (registered.empty()) {
      err << "No Days are registered yet. Create one with: scripts/new-day.sh 1\n";
      return 1;
    }

    std::vector<int> days;
    if (options.all) {
      days = registered;
    } else {
      const int day = options.day.value_or(registered.back());
      if (!registry.create(day)) {
        err << std::format("Day {} is not registered (registered: {})\n", day, joinDays(registered));
        return 1;
      }
      days.push_back(day);
    }

    std::vector<int> parts{1, 2};
    if (options.part) {
      parts = {*options.part};
    }

    int exitCode = 0;
    for (const int day: days) {
      for (const int part: parts) {
        const auto label =
            std::format("Day {:02} · Part {}{}", day, part == 1 ? "One" : "Two", options.example ? " [example]" : "");
        try {
          const auto input = options.example ? loadExampleInput(day, part) : loadPuzzleInput(day);
          const auto solution = registry.create(day);
          solution->exampleMode = options.example;

          const auto start = std::chrono::steady_clock::now();
          const auto answer = part == 1 ? solution->partOne(input) : solution->partTwo(input);
          const auto elapsed = std::chrono::steady_clock::now() - start;

          out << std::format("{}: {}  ({})\n", label, answer.str(), formatDuration(elapsed)) << std::flush;
        } catch (const InputNotFound &e) {
          err << std::format("{}: {}\n", label, e.what()) << std::flush;
          exitCode = 1;
        } catch (const std::exception &e) {
          err << std::format("{}: threw {}\n", label, e.what()) << std::flush;
          exitCode = 1;
        } catch (...) {
          err << std::format("{}: threw an unknown exception\n", label) << std::flush;
          exitCode = 1;
        }
      }
    }
    return exitCode;
  }

} // namespace aoc
