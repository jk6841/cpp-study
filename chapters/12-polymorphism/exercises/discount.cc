#include "discount.h"

// TODO: README의 설명대로 완성한다.
int FixedDiscount::Apply([[maybe_unused]] int price) const { return 0; }

int PercentDiscount::Apply([[maybe_unused]] int price) const { return 0; }

int ApplyAll(
    [[maybe_unused]] int price,
    [[maybe_unused]] const std::vector<std::unique_ptr<PriceRule>>& rules) {
  return 0;
}
