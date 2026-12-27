#ifndef CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_COLLATZ_H_
#define CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_COLLATZ_H_

#include "generator.h"

// start(1 이상)부터 1이 될 때까지. 짝수면 2로 나누고, 홀수면 3배 더하기 1.
Generator<int> Collatz(int start);

#endif  // CPP_STUDY_CHAPTERS_21_COROUTINES_TESTS_COLLATZ_H_
