#pragma once

#include <string>
#include <vector>

#include "AocException.h"

namespace aoc::core {

  class Range {
    long long startId, endId;
    bool invalid = false;
    public:
    Range(const long long startId, const long long endId) : startId(startId), endId(endId) {
    }
    [[nodiscard]] long long getStartId() const { return startId; }
    [[nodiscard]] long long getEndId() const { return endId; }
    [[nodiscard]] bool getInvalid() const { return invalid; }
    [[nodiscard]] std::vector<long long> getFullRange() const;
    [[nodiscard]] bool isInRange(long long id) const;
  public:
    void compressUsingRange(const Range &range);
    [[nodiscard]] std::string toString() const {
      return "Range[" + std::to_string(startId) + "-" + std::to_string(endId) + "]";
    }
  };

} // namespace aoc::core
