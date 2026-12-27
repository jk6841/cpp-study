#ifndef CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_ROLL_DICE_H_
#define CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_ROLL_DICE_H_

#include <vector>

// seed로 만든 난수로 주사위를 count번 굴린다. 값은 1 이상 6 이하다.
// seed와 count가 같으면 결과도 같다.
std::vector<int> RollDice(unsigned int seed, int count);

#endif  // CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_ROLL_DICE_H_
