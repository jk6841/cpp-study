#include "swap_items.h"

#include <utility>

void SwapItems(Item& a, Item& b) {
  Item temp{std::move(a)};
  a = std::move(b);
  b = std::move(temp);
}
