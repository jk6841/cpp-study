#include "roll_dice.h"

#include <random>
#include <vector>

std::vector<int> RollDice(unsigned int seed, int count) {
  std::mt19937 engine{seed};
  std::uniform_int_distribution<int> die{1, 6};
  std::vector<int> rolls;
  for (int i{}; i < count; ++i) {
    rolls.push_back(die(engine));
  }
  return rolls;
}
