#include "move_all.h"

#include <utility>
#include <vector>

void MoveAll(std::vector<Item>& from, std::vector<Item>& to) {
  for (Item& item : from) {
    to.push_back(std::move(item));
  }
  from.clear();
}
