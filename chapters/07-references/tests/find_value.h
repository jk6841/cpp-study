#ifndef CPP_STUDY_CHAPTERS_07_REFERENCES_TESTS_FIND_VALUE_H_
#define CPP_STUDY_CHAPTERS_07_REFERENCES_TESTS_FIND_VALUE_H_

#include <vector>

// target이 처음 나오는 원소의 pointer를 돌려준다. 없으면 nullptr.
const int* FindValue(const std::vector<int>& numbers, int target);

#endif  // CPP_STUDY_CHAPTERS_07_REFERENCES_TESTS_FIND_VALUE_H_
