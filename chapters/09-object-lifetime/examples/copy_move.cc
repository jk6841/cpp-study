#include <format>
#include <iostream>
#include <utility>
#include <vector>

int main() {
  std::vector<int> original{1, 2, 3};

  std::vector<int> copied{original};
  copied.push_back(4);
  std::cout << std::format("원본 {}개, 복사본 {}개\n", original.size(),
                           copied.size());

  const std::vector<int> moved{std::move(original)};
  std::cout << std::format("옮겨 받은 쪽 {}개\n", moved.size());
  // original은 이제 값을 넣기 전에는 내용을 믿지 않는다.
}
