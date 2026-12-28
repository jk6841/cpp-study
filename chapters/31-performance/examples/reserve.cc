#include <cstddef>
#include <iostream>
#include <vector>

// 1000개를 넣는 동안 memory를 새로 잡은 횟수를 센다.
int CountGrowth(bool use_reserve) {
  std::vector<int> values;
  if (use_reserve) {
    values.reserve(1000);
  }
  int growth{};
  for (int i{}; i < 1000; ++i) {
    const std::size_t before{values.capacity()};
    values.push_back(i);
    if (values.capacity() != before) {
      ++growth;
    }
  }
  return growth;
}

int main() {
  std::cout << "reserve 없음: " << CountGrowth(false) << "번\n";
  std::cout << "reserve 있음: " << CountGrowth(true) << "번\n";
}
