#include "relay.h"

#include <format>
#include <utility>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int kind;  // 0: lvalue, 1: const lvalue, 2: rvalue
  int id;
  int copies;
  int left;  // 넘긴 뒤 원본의 id
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, 1, 1, 1},   {1, 1, 1, 1},    {2, 1, 0, -1},    {0, 2, 1, 2},
      {1, 2, 1, 2},   {2, 2, 0, -1},   {0, 0, 1, 0},     {1, 0, 1, 0},
      {2, 0, 0, -1},  {2, 5, 0, -1},   {2, 9, 0, -1},    {0, 9, 1, 9},
      {1, 9, 1, 9},   {2, 100, 0, -1}, {0, 100, 1, 100}, {1, 100, 1, 100},
      {2, 42, 0, -1}, {0, 7, 1, 7},    {1, 8, 1, 8},     {2, 77, 0, -1}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Shelf shelf;
    Item item{test.id};
    Item::copies = 0;
    if (test.kind == 0) {
      Relay(shelf, item);
    } else if (test.kind == 1) {
      Relay(shelf, std::as_const(item));
    } else {
      Relay(shelf, std::move(item));
    }
    const bool stored{shelf.items().size() == 1 &&
                      shelf.items()[0].id == test.id};
    if (!stored || Item::copies != test.copies || item.id != test.left) {
      std::cout << std::format(
          "case {}: kind {}, id {}: 담김 {}, 복사 {}번(기대 {}번), 원본 id "
          "{}(기대 {})\n",
          number, test.kind, test.id, stored, Item::copies, test.copies,
          item.id, test.left);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
