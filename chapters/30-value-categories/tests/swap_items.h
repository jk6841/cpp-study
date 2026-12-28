#ifndef CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_SWAP_ITEMS_H_
#define CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_SWAP_ITEMS_H_

#include "item.h"

// a와 b를 복사 없이 서로 바꾼다. std::swap을 쓰지 않고 std::move로 만든다.
void SwapItems(Item& a, Item& b);

#endif  // CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_SWAP_ITEMS_H_
