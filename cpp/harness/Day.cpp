#include "harness/Day.h"

#include <format>
#include <ranges>
#include <stdexcept>
#include <utility>

namespace aoc {

  DayRegistry &DayRegistry::instance() {
    static DayRegistry registry;
    return registry;
  }

  bool DayRegistry::add(int day, DayFactory factory) {
    if (!factories_.try_emplace(day, std::move(factory)).second) {
      throw std::logic_error(std::format("Day {} is registered more than once", day));
    }
    return true;
  }

  std::unique_ptr<Day> DayRegistry::create(int day) const {
    const auto it = factories_.find(day);
    return it == factories_.end() ? nullptr : it->second();
  }

  std::vector<int> DayRegistry::days() const {
    std::vector<int> result;
    result.reserve(factories_.size());
    for (const auto &day: factories_ | std::views::keys) {
      result.push_back(day);
    }
    return result;
  }

} // namespace aoc
