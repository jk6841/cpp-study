#ifndef CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_RELAY_H_
#define CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_RELAY_H_

#include <utility>
#include <vector>

#include "item.h"

class Shelf {
 public:
  void Add(const Item& item) { items_.push_back(item); }
  void Add(Item&& item) { items_.push_back(std::move(item)); }
  const std::vector<Item>& items() const { return items_; }

 private:
  std::vector<Item> items_;
};

// item을 받은 value category 그대로 shelf.Add에 넘긴다.
template <typename T>
void Relay(Shelf& shelf, T&& item);

#endif  // CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_RELAY_H_
