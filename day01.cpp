#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <unordered_map>

int32_t main() {
  std::ifstream in("./input/day01.txt");
  std::unordered_map<int32_t, uint32_t> counts;
  for (std::string line; in >> line;) {
    int32_t v = std::stoi(line);
    ++counts[v];
  }

  auto comp = [](const auto &p_a, const auto &p_b) { return p_a.second < p_b.second; };
  uint64_t mcProduct = 1;
  uint64_t lcProduct = 1;
  for (uint32_t i = 0; i < 3; ++i) {
    auto minmax = std::minmax_element(counts.begin(), counts.end(), comp);
    lcProduct *= static_cast<uint64_t>(minmax.first->first);
    mcProduct *= static_cast<uint64_t>(minmax.second->first);
    counts.erase(minmax.first);
    counts.erase(minmax.second);
  }
  std::cout << "Part A: " << mcProduct << std::endl;
  std::cout << "Part B: " << lcProduct << std::endl;
}