#ifndef CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_CLOCK_TIME_H_
#define CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_CLOCK_TIME_H_

#include <ostream>

struct ClockTime {
  int hour;    // 0 이상 23 이하
  int minute;  // 0 이상 59 이하
};

// "09:05"처럼 두 자리씩 출력하고 out을 돌려준다.
std::ostream& operator<<(std::ostream& out, ClockTime time);

#endif  // CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_CLOCK_TIME_H_
