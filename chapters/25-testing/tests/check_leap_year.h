#ifndef CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LEAP_YEAR_H_
#define CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LEAP_YEAR_H_

// LeapYearFunction: year(1 이상 3000 이하)가 윤년이면 true.
// 400의 배수는 윤년, 그 밖의 100의 배수는 평년, 그 밖의 4의 배수는 윤년이다.
using LeapYearFunction = bool (*)(int);

// is_leap_year가 위 설명대로 동작하면 true, 하나라도 다르면 false.
bool CheckLeapYear(LeapYearFunction is_leap_year);

#endif  // CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_LEAP_YEAR_H_
