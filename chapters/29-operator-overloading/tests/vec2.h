#ifndef CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_VEC2_H_
#define CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_VEC2_H_

struct Vec2 {
  int x;
  int y;
};

// 같은 자리끼리 더한 값과 뺀 값을 돌려준다.
Vec2 operator+(Vec2 left, Vec2 right);
Vec2 operator-(Vec2 left, Vec2 right);

// x와 y가 모두 같으면 true.
bool operator==(Vec2 left, Vec2 right);

#endif  // CPP_STUDY_CHAPTERS_29_OPERATOR_OVERLOADING_TESTS_VEC2_H_
