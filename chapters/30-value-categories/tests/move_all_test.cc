#include "move_all.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> from;
  std::vector<int> to;
  std::vector<int> expected;
};

std::vector<Item> Make(const std::vector<int>& ids) {
  std::vector<Item> items;
  for (const int id : ids) {
    items.emplace_back(id);
  }
  return items;
}

std::vector<int> Ids(const std::vector<Item>& items) {
  std::vector<int> ids;
  for (const Item& item : items) {
    ids.push_back(item.id);
  }
  return ids;
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{1}, {}, {1}},
      {{1, 2}, {}, {1, 2}},
      {{1, 2, 3}, {}, {1, 2, 3}},
      {{2}, {1}, {1, 2}},
      {{3, 4}, {1, 2}, {1, 2, 3, 4}},
      {{5}, {1, 2, 3, 4}, {1, 2, 3, 4, 5}},
      {{1, 2, 3, 4, 5}, {6}, {6, 1, 2, 3, 4, 5}},
      {{}, {1}, {1}},
      {{}, {}, {}},
      {{7, 7}, {7}, {7, 7, 7}},
      {{0}, {0}, {0, 0}},
      {{9, 8, 7}, {6, 5, 4}, {6, 5, 4, 9, 8, 7}},
      {{10, 20, 30, 40}, {}, {10, 20, 30, 40}},
      {{100}, {200}, {200, 100}},
      {{1, 3, 5, 7, 9}, {2, 4, 6, 8}, {2, 4, 6, 8, 1, 3, 5, 7, 9}},
      {{42}, {}, {42}},
      {{4, 3, 2, 1}, {0}, {0, 4, 3, 2, 1}},
      {{6, 6, 6, 6}, {}, {6, 6, 6, 6}},
      {{11, 12}, {13, 14}, {13, 14, 11, 12}},
      {{1, 2, 3, 4, 5, 6, 7, 8, 9, 10},
       {11},
       {11, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<Item> from{Make(test.from)};
    std::vector<Item> to{Make(test.to)};
    Item::copies = 0;
    MoveAll(from, to);
    const std::vector<int> actual{Ids(to)};
    if (actual != test.expected || !from.empty() || Item::copies != 0) {
      std::cout << std::format(
          "case {}: from {}, to {}: 기대 {}, 실제 {} (from에 남은 {}개, 복사 "
          "{}번)\n",
          number, ToString(test.from), ToString(test.to),
          ToString(test.expected), ToString(actual), from.size(), Item::copies);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
