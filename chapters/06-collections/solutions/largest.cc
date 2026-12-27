#include "largest.h"

int Largest(const std::vector<int>& numbers) {
  if (numbers.empty()) {
    return 0;
  }
  int largest{numbers[0]};
  for (const int number : numbers) {
    if (number > largest) {
      largest = number;
    }
  }
  return largest;
}
