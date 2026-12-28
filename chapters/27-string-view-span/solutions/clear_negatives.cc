#include "clear_negatives.h"

#include <span>

void ClearNegatives(std::span<int> values) {
  for (int& value : values) {
    if (value < 0) {
      value = 0;
    }
  }
}
