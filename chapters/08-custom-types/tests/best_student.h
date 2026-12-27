#ifndef CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BEST_STUDENT_H_
#define CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BEST_STUDENT_H_

#include <string>
#include <vector>

struct Student {
  std::string name;
  int score{};
};

// 점수가 가장 높은 학생의 이름. 같으면 앞의 학생, 아무도 없으면 "".
std::string BestStudent(const std::vector<Student>& students);

#endif  // CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_BEST_STUDENT_H_
