#include "inventory.h"

#include <format>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<std::string> names;  // 이 순서로 Add한다.
  std::string take;
  int found_index;  // names의 어느 것이 나와야 하는가. 없으면 -1.
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, "a", -1},
      {{"a"}, "a", 0},
      {{"a"}, "b", -1},
      {{"a", "b"}, "a", 0},
      {{"a", "b"}, "b", 1},
      {{"a", "b"}, "c", -1},
      {{"a", "a"}, "a", 0},
      {{"b", "a", "a"}, "a", 1},
      {{"a", "b", "c"}, "b", 1},
      {{"a", "b", "c"}, "c", 2},
      {{"x", "y", "z", "w"}, "w", 3},
      {{"pen", "cup", "pen"}, "pen", 0},
      {{"pen", "cup", "pen"}, "cup", 1},
      {{""}, "", 0},
      {{"a"}, "", -1},
      {{"sword", "shield"}, "bow", -1},
      {{"1", "2", "3", "4", "5"}, "3", 2},
      {{"A"}, "a", -1},
      {{"key", "key", "key"}, "key", 0},
      {{"map", "lamp", "rope", "coin", "gem"}, "gem", 4}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Inventory inventory;
    std::vector<const Item*> addresses;
    for (const std::string& name : test.names) {
      auto item{std::make_unique<Item>()};
      item->name = name;
      addresses.push_back(item.get());
      inventory.Add(std::move(item));
    }
    inventory.Add(nullptr);

    const int before{inventory.size()};
    const std::unique_ptr<Item> taken{inventory.Take(test.take)};
    const Item* expected{nullptr};
    int left{static_cast<int>(test.names.size())};
    if (test.found_index >= 0) {
      expected = addresses[static_cast<std::size_t>(test.found_index)];
      --left;
    }
    if (before != static_cast<int>(test.names.size()) ||
        taken.get() != expected || inventory.size() != left) {
      std::cout << std::format(
          "case {}: Take(\"{}\"): 처음 {}개, 꺼낸 뒤 기대 {}개 실제 {}개, "
          "Item {}\n",
          number, test.take, before, left, inventory.size(),
          taken.get() == expected ? "맞음" : "다름");
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
