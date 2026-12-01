#include "harness/InputFiles.h"

#include <format>
#include <fstream>
#include <sstream>

namespace aoc {

  std::filesystem::path rootDir() { return AOC_ROOT_DIR; }

  std::filesystem::path puzzleInputPath(int day) { return rootDir() / "input" / std::format("day{:02}.txt", day); }

  std::filesystem::path exampleInputPath(int day, int part) {
    const auto examples = rootDir() / "examples";
    if (part == 2) {
      if (auto partTwo = examples / std::format("day{:02}-2.txt", day); std::filesystem::exists(partTwo)) {
        return partTwo;
      }
    }
    return examples / std::format("day{:02}.txt", day);
  }

  Input loadInputFile(const std::filesystem::path &path, std::string_view kind) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
      throw InputNotFound(std::format("{} not found: {}", kind, path.string()));
    }
    std::ostringstream contents;
    contents << file.rdbuf();
    return Input::fromString(contents.str());
  }

  Input loadPuzzleInput(int day) { return loadInputFile(puzzleInputPath(day), "Puzzle Input"); }

  Input loadExampleInput(int day, int part) { return loadInputFile(exampleInputPath(day, part), "Example Input"); }

} // namespace aoc
