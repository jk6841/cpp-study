#include "even_numbers.h"

std::vector<int> EvenNumbers(const std::vector<int>& numbers) {
  std::vector<int> evens;
  for (const int number : numbers) {
    if (number % 2 == 0) {
      evens.push_back(number);
    }
  }
  return evens;
}
