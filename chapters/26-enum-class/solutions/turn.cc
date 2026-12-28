#include "turn.h"

Direction Turn(Direction direction, int quarter_turns) {
  // %의 결과는 음수일 수 있어서 4를 더하고 한 번 더 나눈다.
  const int turns{(quarter_turns % 4 + 4) % 4};
  return static_cast<Direction>((static_cast<int>(direction) + turns) % 4);
}
