#include "turn.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  Direction from;
  int turns;
  Direction expected;
};

const char* Name(Direction direction) {
  switch (direction) {
    case Direction::kNorth:
      return "kNorth";
    case Direction::kEast:
      return "kEast";
    case Direction::kSouth:
      return "kSouth";
    case Direction::kWest:
      return "kWest";
  }
  return "?";
}

}  // namespace

int main() {
  const std::vector<Args> cases{{Direction::kNorth, 0, Direction::kNorth},
                                {Direction::kNorth, 1, Direction::kEast},
                                {Direction::kNorth, 2, Direction::kSouth},
                                {Direction::kNorth, 3, Direction::kWest},
                                {Direction::kNorth, 4, Direction::kNorth},
                                {Direction::kEast, 1, Direction::kSouth},
                                {Direction::kSouth, 1, Direction::kWest},
                                {Direction::kWest, 1, Direction::kNorth},
                                {Direction::kNorth, -1, Direction::kWest},
                                {Direction::kEast, -1, Direction::kNorth},
                                {Direction::kSouth, -2, Direction::kNorth},
                                {Direction::kWest, -3, Direction::kNorth},
                                {Direction::kNorth, -4, Direction::kNorth},
                                {Direction::kNorth, -5, Direction::kWest},
                                {Direction::kEast, 7, Direction::kNorth},
                                {Direction::kSouth, -7, Direction::kWest},
                                {Direction::kWest, 1000, Direction::kWest},
                                {Direction::kNorth, -1000, Direction::kNorth},
                                {Direction::kEast, 999, Direction::kNorth},
                                {Direction::kSouth, -999, Direction::kWest}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const Direction actual{Turn(test.from, test.turns)};
    if (actual != test.expected) {
      std::cout << std::format("case {} Turn({}, {}): 기대 {}, 실제 {}\n",
                               number, Name(test.from), test.turns,
                               Name(test.expected), Name(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
