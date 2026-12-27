#ifndef CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DIVIDE_H_
#define CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DIVIDE_H_

// a / b. b가 0이면 std::invalid_argument를 던진다.
// 결과가 int를 벗어나면 std::overflow_error를 던진다.
int Divide(int a, int b);

#endif  // CPP_STUDY_CHAPTERS_11_ERROR_HANDLING_TESTS_DIVIDE_H_
