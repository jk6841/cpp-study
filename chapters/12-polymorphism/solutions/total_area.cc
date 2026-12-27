#include "total_area.h"

int TotalArea(const std::vector<std::unique_ptr<Figure>>& figures) {
  int total{};
  for (const std::unique_ptr<Figure>& figure : figures) {
    total += figure->Area();
  }
  return total;
}
