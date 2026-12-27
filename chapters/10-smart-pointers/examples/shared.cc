#include <format>
#include <iostream>
#include <memory>

int main() {
  auto owner{std::make_shared<int>(10)};
  const std::weak_ptr<int> watcher{owner};
  {
    const std::shared_ptr<int> other{owner};
    std::cout << std::format("소유자 {}명\n", owner.use_count());
  }
  std::cout << std::format("소유자 {}명\n", owner.use_count());

  owner.reset();
  std::cout << std::format("사라졌다: {}\n", watcher.expired());
}
