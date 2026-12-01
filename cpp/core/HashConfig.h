//
// Created by Jamie Briggs on 20/12/2024.
//

#ifndef HASHCONFIG_H
#define HASHCONFIG_H

#include <cstddef>
#include <functional>
#include <utility>

#include "core/Hash.h"
#include "core/Pair.h"

namespace std {
  template<>
  struct hash<std::pair<aoc::core::Pair, aoc::core::Pair>> {
    std::size_t operator()(const std::pair<aoc::core::Pair, aoc::core::Pair>& p) const noexcept {
      std::size_t seed = 0;
      aoc::core::hashCombine(seed, p.first);
      aoc::core::hashCombine(seed, p.second);
      return seed;
    }
  };
}

#endif //HASHCONFIG_H
