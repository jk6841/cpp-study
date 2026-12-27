#ifndef CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_LARGER_H_
#define CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_LARGER_H_

struct Rectangle {
  int width{};
  int height{};
};

// 넓이가 더 큰 사각형을 돌려준다. 넓이가 같으면 a.
Rectangle Larger(const Rectangle& a, const Rectangle& b);

#endif  // CPP_STUDY_CHAPTERS_08_CUSTOM_TYPES_TESTS_LARGER_H_
