#ifndef CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COINS_H_
#define CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COINS_H_

#include <vector>

// enumerator의 값이 동전의 금액이다.
enum class Coin { kTen = 10, kFifty = 50, kHundred = 100, kFiveHundred = 500 };

// 동전 금액의 합을 돌려준다. 동전은 1000개 이하다.
int TotalValue(const std::vector<Coin>& coins);

#endif  // CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_COINS_H_
