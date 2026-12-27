#ifndef CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_SHARE_H_
#define CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_SHARE_H_

#include <memory>
#include <vector>

// value를 함께 소유하는 shared_ptr를 count개 담아 돌려준다.
// count가 0 이하면 빈 vector.
std::vector<std::shared_ptr<int>> Share(const std::shared_ptr<int>& value,
                                        int count);

#endif  // CPP_STUDY_CHAPTERS_10_SMART_POINTERS_TESTS_SHARE_H_
