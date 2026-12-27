#ifndef CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_DIGITS_H_
#define CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_DIGITS_H_

#include "generator.h"

// number의 숫자를 뒤 자리부터 낸다. 0 이상이고, 0은 0 하나를 낸다.
Generator<int> Digits(int number);

#endif  // CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_DIGITS_H_
