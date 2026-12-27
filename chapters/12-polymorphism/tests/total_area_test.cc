#include "total_area.h"

#include <format>
#include <memory>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> areas;
  int expected;
};

class Fixed : public Figure {
 public:
  explicit Fixed(int area) : area_{area} {}
  int Area() const override { return area_; }

 private:
  int area_;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, 0},
                                {{0}, 0},
                                {{1}, 1},
                                {{5}, 5},
                                {{1, 2}, 3},
                                {{2, 1}, 3},
                                {{0, 0}, 0},
                                {{1, 2, 3}, 6},
                                {{3, 3, 3}, 9},
                                {{10, 20, 30}, 60},
                                {{100}, 100},
                                {{7, 0, 7}, 14},
                                {{1, 1, 1, 1, 1}, 5},
                                {{1, 2, 3, 4, 5}, 15},
                                {{50, 50}, 100},
                                {{999, 1}, 1000},
                                {{4, 9, 16, 25}, 54},
                                {{0, 100, 0}, 100},
                                {{1000, 2000, 3000}, 6000},
                                {{2, 4, 8, 16, 32, 64}, 126}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<std::unique_ptr<Figure>> figures;
    for (const int area : test.areas) {
      figures.push_back(std::make_unique<Fixed>(area));
    }
    const int actual{TotalArea(figures)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: TotalArea({}): 기대 {}, 실제 {}\n",
                               number, ToString(test.areas), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
