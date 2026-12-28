#include "vec2.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  Vec2 left;
  Vec2 right;
  Vec2 sum;
  Vec2 difference;
  bool equal;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{0, 0}, {0, 0}, {0, 0}, {0, 0}, true},
      {{1, 0}, {0, 0}, {1, 0}, {1, 0}, false},
      {{0, 1}, {0, 0}, {0, 1}, {0, 1}, false},
      {{0, 0}, {1, 0}, {1, 0}, {-1, 0}, false},
      {{1, 2}, {3, 4}, {4, 6}, {-2, -2}, false},
      {{3, 4}, {1, 2}, {4, 6}, {2, 2}, false},
      {{1, 1}, {1, 1}, {2, 2}, {0, 0}, true},
      {{-1, -1}, {1, 1}, {0, 0}, {-2, -2}, false},
      {{5, -5}, {5, -5}, {10, -10}, {0, 0}, true},
      {{10, 20}, {10, 21}, {20, 41}, {0, -1}, false},
      {{10, 20}, {11, 20}, {21, 40}, {-1, 0}, false},
      {{100, 0}, {0, 100}, {100, 100}, {100, -100}, false},
      {{-7, 3}, {2, -9}, {-5, -6}, {-9, 12}, false},
      {{1, 2}, {2, 1}, {3, 3}, {-1, 1}, false},
      {{8, 8}, {-8, -8}, {0, 0}, {16, 16}, false},
      {{1000, 1000}, {1000, 1000}, {2000, 2000}, {0, 0}, true},
      {{0, 5}, {0, 6}, {0, 11}, {0, -1}, false},
      {{9, 0}, {8, 0}, {17, 0}, {1, 0}, false},
      {{-3, -4}, {-3, -4}, {-6, -8}, {0, 0}, true},
      {{42, 7}, {-42, -7}, {0, 0}, {84, 14}, false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const Vec2 sum{test.left + test.right};
    const Vec2 difference{test.left - test.right};
    const bool equal{test.left == test.right};
    if (sum.x != test.sum.x || sum.y != test.sum.y ||
        difference.x != test.difference.x ||
        difference.y != test.difference.y || equal != test.equal) {
      std::cout << std::format("case {}: ({}, {})와 ({}, {})\n", number,
                               test.left.x, test.left.y, test.right.x,
                               test.right.y);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
