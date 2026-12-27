#ifndef CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_INVENTORY_H_
#define CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_INVENTORY_H_

#include <memory>
#include <string>
#include <vector>

struct Item {
  std::string name;
  int count{};
};

// Item을 소유한다.
class Inventory {
 public:
  // nullptr은 넣지 않는다.
  void Add(std::unique_ptr<Item> item);

  // 이름이 같은 첫 Item을 꺼내 소유권을 넘긴다. 없으면 nullptr.
  std::unique_ptr<Item> Take(const std::string& name);

  int size() const;

 private:
  std::vector<std::unique_ptr<Item>> items_;
};

#endif  // CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_INVENTORY_H_
