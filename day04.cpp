#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>

bool doesProduce(uint32_t p_prefixLength, const std::string &p_target) {
  std::string prefix = p_target.substr(0, p_prefixLength);
  for (size_t i = p_prefixLength; i < p_target.length(); ++i) {
    if (p_target[i] != '?' && p_target[i] != prefix[i % p_prefixLength]) {
      if (prefix[i % p_prefixLength] == '?') {
        prefix[i % p_prefixLength] = p_target[i];
      } else {
        return false;
      }
    }
  }
  return true;
}

uint32_t getMinInstructionLength(const std::string &p_string) {
  auto beg = p_string.find_first_not_of("?");
  if (beg == std::string::npos) {
    return 1;
  }
  auto end = p_string.find_last_not_of("?");
  std::string trimmed = p_string.substr(beg, end - beg + 1);

  for (uint32_t i = 1; i <= trimmed.length(); ++i) {
    if (doesProduce(i, trimmed)) {
      return i;
    }
  }

  assert(false);
}

int32_t main() {
  std::ifstream in("./input/day04.txt");
  std::string combined;
  uint32_t sum = 0;
  for (std::string barcode; in >> barcode;) {
    sum += getMinInstructionLength(barcode);
    combined += barcode;
  }
  std::cout << "Part A: " << sum << std::endl;
  std::cout << "Part B: " << getMinInstructionLength(combined) << std::endl;
}