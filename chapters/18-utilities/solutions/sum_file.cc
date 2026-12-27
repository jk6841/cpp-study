#include "sum_file.h"

#include <fstream>
#include <string>

int SumFile(const std::string& path) {
  std::ifstream file{path};
  if (!file) {
    return -1;
  }
  int sum{};
  int value{};
  while (file >> value) {
    sum += value;
  }
  return sum;
}
