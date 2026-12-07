#include <cstdint>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <unordered_set>
#include <vector>

template <uint64_t V> uint64_t append(uint64_t p_base) { return 10 * p_base + V; }
template <uint64_t V> uint64_t multiply(uint64_t p_base) { return p_base * V; }
template <uint64_t V> uint64_t divide(uint64_t p_base) { return p_base / V; }

template <uint64_t A, uint64_t B> uint64_t replace(uint64_t p_base) {
  if (p_base == 0) {
    return A == 0 ? B : 0;
  }
  uint64_t result = 0;
  uint64_t factor = 1;
  while (p_base != 0) {
    uint64_t digit = p_base % 10;
    result += factor * (digit == A ? B : digit);
    factor *= 10;
    p_base /= 10;
  }
  return result;
}

uint64_t oct(uint64_t p_base) {
  uint64_t result = 0;
  uint64_t factor = 1;
  while (p_base != 0) {
    result += factor * (p_base % 8);
    factor *= 10;
    p_base /= 8;
  }
  return result;
}

auto bksp = divide<10>;

std::vector<std::function<uint64_t(uint64_t)>> sampleOps{
    append<9>, multiply<9>, divide<2>, replace<1, 9>, oct, bksp,
};

std::vector<std::function<uint64_t(uint64_t)>> ops{
    replace<0, 9>, append<5>, replace<1, 9>, oct, multiply<7>, bksp, append<7>, multiply<9>, divide<3>,
};

std::unordered_map<uint64_t, uint8_t> minDepths;

void searchA(uint64_t p_base, uint32_t p_depth = 0) {
  if (p_depth == 4) {
    return;
  }
  if (auto it = minDepths.find(p_base); it == minDepths.end() || p_depth < it->second) {
    minDepths[p_base] = p_depth;
    for (auto op : ops) {
      searchA(op(p_base), p_depth + 1);
    }
  }
}

std::unordered_set<uint64_t> numbers;

void searchB(uint64_t p_base) {
  if (numbers.find(p_base) == numbers.end()) {
    numbers.insert(p_base);
    for (auto op : ops) {
      if (uint64_t next = op(p_base); next < 10000) {
        searchB(next);
      }
    }
  }
}

int32_t main() {
  searchA(0);
  uint64_t sum = std::accumulate(minDepths.begin(), minDepths.end(), 0,
                                 [](uint64_t p_value, const auto &p_it) { return p_value += p_it.first; });
  std::cout << "Part A: " << sum << std::endl;

  searchB(0);
  sum = std::accumulate(numbers.begin(), numbers.end(), 0);
  std::cout << "Part B: " << sum << std::endl;
}