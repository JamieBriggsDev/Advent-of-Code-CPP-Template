#pragma once

#include <cstddef>
#include <functional>

namespace aoc::core {

  /// Mixes `value`'s hash into `seed` (boost::hash_combine). Order-sensitive, so
  /// combining (a, b) and (b, a) gives different results.
  template <typename T>
  void hashCombine(std::size_t &seed, const T &value) {
    seed ^= std::hash<T>{}(value) + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
  }

} // namespace aoc::core
