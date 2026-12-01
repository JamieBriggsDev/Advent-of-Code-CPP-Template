#include "harness/Input.h"

#include <utility>

namespace aoc {

  Input::Input(std::vector<std::string> lines) : lines_(std::move(lines)) {}

  Input Input::fromString(std::string_view text) {
    if (text.starts_with('\n')) {
      text.remove_prefix(1);
    }
    std::vector<std::string> lines;
    while (!text.empty()) {
      const auto end = text.find('\n');
      auto line = text.substr(0, end);
      if (line.ends_with('\r')) {
        line.remove_suffix(1);
      }
      lines.emplace_back(line);
      if (end == std::string_view::npos) {
        break;
      }
      text.remove_prefix(end + 1);
    }
    return Input(std::move(lines));
  }

  std::vector<std::vector<std::string>> Input::blocks() const {
    std::vector<std::vector<std::string>> result;
    std::vector<std::string> current;
    for (const auto &line: lines_) {
      if (line.empty()) {
        if (!current.empty()) {
          result.push_back(std::move(current));
          current.clear();
        }
      } else {
        current.push_back(line);
      }
    }
    if (!current.empty()) {
      result.push_back(std::move(current));
    }
    return result;
  }

  std::string Input::text() const {
    std::string result;
    for (std::size_t i = 0; i < lines_.size(); ++i) {
      if (i > 0) {
        result += '\n';
      }
      result += lines_[i];
    }
    return result;
  }

} // namespace aoc
