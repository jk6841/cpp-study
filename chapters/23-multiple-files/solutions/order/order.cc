#include "order.h"

#include <vector>

#include "price.h"

int Total(const std::vector<int>& prices) {
  if (prices.empty()) {
    return 0;
  }
  const int subtotal{Subtotal(prices)};
  if (subtotal >= kFreeShippingLimit) {
    return subtotal;
  }
  return subtotal + kShippingFee;
}
