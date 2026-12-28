#include <iostream>
#include <vector>

int Twice(int value) { return value * 2; }

struct Case {
  int input;
  int expected;
};

// 입력과 기대한 값을 표로 적고 하나씩 비교한다.
int main() {
  const std::vector<Case> cases{{0, 0}, {1, 2}, {-3, -6}};
  int failures{};
  for (const Case& test : cases) {
    if (Twice(test.input) != test.expected) {
      std::cout << "Twice(" << test.input << ") 실패\n";
      ++failures;
    }
  }
  std::cout << failures << "개 실패\n";
  return failures == 0 ? 0 : 1;
}
