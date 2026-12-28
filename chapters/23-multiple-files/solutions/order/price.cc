#include "price.h"

#include <vector>

int Subtotal(const std::vector<int>& prices) {
  int sum{};
  for (const int price : prices) {
    sum += price;
  }
  return sum;
}
