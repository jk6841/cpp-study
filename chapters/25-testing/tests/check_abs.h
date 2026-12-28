#ifndef CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_ABS_H_
#define CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_ABS_H_

// AbsFunction: -1000 이상 1000 이하의 x를 받아 절댓값을 돌려준다.
using AbsFunction = int (*)(int);

// abs_function가 위 설명대로 동작하면 true, 하나라도 다르면 false.
bool CheckAbs(AbsFunction abs_function);

#endif  // CPP_STUDY_CHAPTERS_25_TESTING_TESTS_CHECK_ABS_H_
