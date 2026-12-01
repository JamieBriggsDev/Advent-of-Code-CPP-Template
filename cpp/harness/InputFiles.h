#pragma once

#include <filesystem>
#include <stdexcept>

#include "harness/Input.h"

namespace aoc {

  /// Thrown when an input file is missing.
  class InputNotFound : public std::runtime_error {
  public:
    using std::runtime_error::runtime_error;
  };

  /// The project root, baked in at build time, so paths work from any working directory.
  std::filesystem::path rootDir();

  /// input/dayNN.txt
  std::filesystem::path puzzleInputPath(int day);

  /// examples/dayNN-2.txt for Part Two when that file exists, otherwise examples/dayNN.txt.
  std::filesystem::path exampleInputPath(int day, int part = 1);

  /// Throw InputNotFound if the file is missing.
  Input loadInputFile(const std::filesystem::path &path, std::string_view kind);
  Input loadPuzzleInput(int day);
  Input loadExampleInput(int day, int part = 1);

} // namespace aoc
