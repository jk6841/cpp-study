#ifndef CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_CLAMP_H_
#define CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_CLAMP_H_

// ClampFunction(value, low, high): value를 low 이상 high 이하로 맞춘다.
// low <= high이고 모든 값은 -1000 이상 1000 이하다.
using ClampFunction = int (*)(int, int, int);

// clamp가 위 설명대로 동작하면 true, 하나라도 다르면 false.
bool CheckClamp(ClampFunction clamp);

#endif  // CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_CLAMP_H_
