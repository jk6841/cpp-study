#ifndef CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TURN_H_
#define CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TURN_H_

// 시계 방향 순서다.
enum class Direction { kNorth, kEast, kSouth, kWest };

// direction에서 quarter_turns번 90도씩 돈 방향을 돌려준다.
// 양수는 시계 방향, 음수는 반시계 방향이다. 범위는 -1000 이상 1000 이하다.
Direction Turn(Direction direction, int quarter_turns);

#endif  // CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TURN_H_
