#include "discount.h"

int FixedDiscount::Apply(int price) const {
  return price > amount_ ? price - amount_ : 0;
}

int PercentDiscount::Apply(int price) const {
  return price - price * percent_ / 100;
}

int ApplyAll(int price, const std::vector<std::unique_ptr<PriceRule>>& rules) {
  for (const std::unique_ptr<PriceRule>& rule : rules) {
    price = rule->Apply(price);
  }
  return price;
}
