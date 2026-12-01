#include <iostream>
#include <string_view>
#include <vector>

#include "harness/Cli.h"

int main(int argc, char *argv[]) {
  const std::vector<std::string_view> args(argv + 1, argv + argc);
  const auto options = aoc::parseArgs(args);
  if (!options) {
    std::cerr << "error: " << options.error() << "\n\n" << aoc::usage();
    return 2;
  }
  return aoc::run(*options, std::cout, std::cerr);
}
