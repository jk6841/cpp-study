#include "stack.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<int> ops;     // -1은 Pop, 나머지는 Push
  std::vector<int> popped;  // 비어 있을 때는 -1
  int size;
};

}  // namespace

int main() {
  const std::vector<Args> cases{{{}, {}, 0},
                                {{1}, {}, 1},
                                {{-1}, {-1}, 0},
                                {{1, -1}, {1}, 0},
                                {{1, 2, -1}, {2}, 1},
                                {{1, 2, -1, -1}, {2, 1}, 0},
                                {{1, -1, -1}, {1, -1}, 0},
                                {{-1, -1, 1}, {-1, -1}, 1},
                                {{1, 2, 3}, {}, 3},
                                {{1, 2, 3, -1, -1, -1}, {3, 2, 1}, 0},
                                {{1, -1, 2, -1, 3, -1}, {1, 2, 3}, 0},
                                {{5, 5, -1}, {5}, 1},
                                {{0, -1}, {0}, 0},
                                {{1, 2, -1, 3, -1, -1}, {2, 3, 1}, 0},
                                {{9, 8, 7, -1, 6, -1}, {7, 6}, 2},
                                {{1, 2, 3, 4, 5, -1}, {5}, 4},
                                {{-1, 2, -1, -1, 4}, {-1, 2, -1}, 1},
                                {{10, 20, 30, -1, -1, 40}, {30, 20}, 2},
                                {{1, 1, 1, -1, 1}, {1}, 3},
                                {{1, 2, 3, 4, -1, -1, 5, 6, -1}, {4, 3, 6}, 3}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    Stack<int> numbers;
    Stack<std::string> words;
    std::vector<int> popped;
    bool words_match{true};
    for (const int op : test.ops) {
      if (op >= 0) {
        numbers.Push(op);
        words.Push(std::to_string(op));
        continue;
      }
      const std::optional<int> value{numbers.Pop()};
      const std::optional<std::string> word{words.Pop()};
      popped.push_back(value.value_or(-1));
      words_match = words_match && word.has_value() == value.has_value() &&
                    (!word || *word == std::to_string(*value));
    }
    if (popped != test.popped || numbers.Size() != test.size || !words_match ||
        words.Size() != test.size) {
      std::cout << std::format(
          "case {}: ops {}: 기대 pop {} size {}, 실제 pop {} size {}\n", number,
          ToString(test.ops), ToString(test.popped), test.size,
          ToString(popped), numbers.Size());
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
