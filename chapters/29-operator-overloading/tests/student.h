#ifndef CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_STUDENT_H_
#define CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_STUDENT_H_

#include <string>

struct Student {
  std::string name;
  int score;
};

// a가 b보다 앞 순위면 true. 점수가 높은 학생이 앞이고,
// 점수가 같으면 name이 사전 순서로 앞선 학생이 앞이다.
bool operator<(const Student& a, const Student& b);

#endif  // CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_STUDENT_H_
