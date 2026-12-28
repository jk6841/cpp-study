#ifndef CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_ITEM_H_
#define CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_ITEM_H_

// 복사한 횟수를 세는 type. 이동하면 원본의 id가 -1이 된다.
struct Item {
  Item() = default;
  explicit Item(int value) : id{value} {}
  Item(const Item& other) : id{other.id} { ++copies; }
  Item(Item&& other) noexcept : id{other.id} { other.id = -1; }

  Item& operator=(const Item& other) {
    id = other.id;
    ++copies;
    return *this;
  }

  Item& operator=(Item&& other) noexcept {
    if (this != &other) {
      id = other.id;
      other.id = -1;
    }
    return *this;
  }

  int id{0};
  static inline int copies{0};
};

#endif  // CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_ITEM_H_
