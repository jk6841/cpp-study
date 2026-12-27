#include "add_bonus.h"

void AddBonus(std::vector<int>& scores, int bonus) {
  for (int& score : scores) {
    score += bonus;
    if (score > 100) {
      score = 100;
    }
  }
}
