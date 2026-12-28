#ifndef CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_LINKED_LIST_H_
#define CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_LINKED_LIST_H_

#include <memory>
#include <vector>

// std::list 없이 만드는 singly linked list.
class LinkedList {
 public:
  void PushFront(int value);
  void PushBack(int value);
  // 앞에서 처음 만나는 value 하나를 없앤다. 없으면 false.
  bool Remove(int value);
  // 앞에서부터의 값
  std::vector<int> ToVector() const;

 private:
  struct Node {
    int value;
    std::unique_ptr<Node> next;
  };

  std::unique_ptr<Node> head_;
};

#endif  // CPP_STUDY_CHAPTERS_32_DATA_STRUCTURES_TESTS_LINKED_LIST_H_
