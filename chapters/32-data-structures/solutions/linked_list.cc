#include "linked_list.h"

#include <memory>
#include <utility>
#include <vector>

void LinkedList::PushFront(int value) {
  head_ = std::make_unique<Node>(value, std::move(head_));
}

void LinkedList::PushBack(int value) {
  std::unique_ptr<Node>* link{&head_};
  while (*link != nullptr) {
    link = &(*link)->next;
  }
  *link = std::make_unique<Node>(value, nullptr);
}

bool LinkedList::Remove(int value) {
  std::unique_ptr<Node>* link{&head_};
  while (*link != nullptr) {
    if ((*link)->value == value) {
      // 뒤를 먼저 꺼낸 다음 대입해야 지워지는 node를 다시 읽지 않는다.
      std::unique_ptr<Node> rest{std::move((*link)->next)};
      *link = std::move(rest);
      return true;
    }
    link = &(*link)->next;
  }
  return false;
}

std::vector<int> LinkedList::ToVector() const {
  std::vector<int> values;
  for (const Node* node{head_.get()}; node != nullptr;
       node = node->next.get()) {
    values.push_back(node->value);
  }
  return values;
}
