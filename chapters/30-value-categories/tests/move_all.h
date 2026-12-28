#ifndef CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_MOVE_ALL_H_
#define CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_MOVE_ALL_H_

#include <vector>

#include "item.h"

// from의 모든 Item을 복사 없이 순서대로 to의 뒤에 옮기고, from을 비운다.
void MoveAll(std::vector<Item>& from, std::vector<Item>& to);

#endif  // CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_MOVE_ALL_H_
