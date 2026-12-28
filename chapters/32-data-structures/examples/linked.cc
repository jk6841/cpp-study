#include <iostream>
#include <memory>
#include <utility>

struct Node {
  int value;
  std::unique_ptr<Node> next;
};

int main() {
  std::unique_ptr<Node> head;
  for (int value{1}; value <= 3; ++value) {
    // 새 node가 이전 head를 가진다.
    head = std::make_unique<Node>(value, std::move(head));
  }
  for (const Node* node{head.get()}; node != nullptr; node = node->next.get()) {
    std::cout << node->value << '\n';
  }
}
