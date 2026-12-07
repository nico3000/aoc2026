#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <optional>
#include <vector>

struct Point2D {
  uint32_t x;
  uint32_t y;

  bool operator<(const Point2D &p_other) const { return y < p_other.y || (y == p_other.y && x < p_other.x); }
  Point2D operator+(const Point2D &p_other) const { return {x + p_other.x, y + p_other.y}; }
  Point2D operator-(const Point2D &p_other) const { return {x - p_other.x, y - p_other.y}; }

  Point2D rotate90(std::optional<Point2D> p_origin = std::nullopt) const {
    return p_origin ? (*this - p_origin.value()).rotate90() + p_origin.value() : Point2D{-y, x};
  }
};

int32_t main() {
  std::ifstream in("./input/day03.txt");
  std::vector<Point2D> trees;

  auto doesTreeExist = [&trees](const Point2D &p_point) {
    return std::binary_search(trees.begin(), trees.end(), p_point);
  };

  std::string line;
  for (uint32_t y = 0; in >> line; ++y) {
    size_t x = static_cast<size_t>(-1);
    while ((x = line.find('#', x + 1)) != std::string::npos) {
      trees.emplace_back(Point2D{static_cast<uint32_t>(x), y});
    }
  }

  uint32_t partA = 0;
  uint32_t partB = 0;
  for (size_t i = 0; i < trees.size(); ++i) {
    const Point2D &a = trees[i];
    for (size_t j = i + 1; j < trees.size(); ++j) {
      const Point2D &b = trees[j];
      if (a.x < b.x) {
        Point2D c = b.rotate90(a);
        Point2D d = b + c - a;
        if (doesTreeExist(c) && doesTreeExist(d)) {
          ++partB;
          if (a.y == b.y) {
            ++partA;
          }
        }
      }
    }
  }

  std::cout << "Part A: " << partA << std::endl;
  std::cout << "Part B: " << partB << std::endl;
}