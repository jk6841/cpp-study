#ifndef CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TRAFFIC_LIGHT_H_
#define CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TRAFFIC_LIGHT_H_

// 신호는 초록 -> 노랑 -> 빨강 -> 초록 순서로 바뀐다.
enum class Light { kGreen, kYellow, kRed };

// light에서 신호가 steps번 바뀐 뒤의 색을 돌려준다. steps는 0 이상이다.
Light After(Light light, int steps);

#endif  // CPP_STUDY_CHAPTERS_26_ENUM_CLASS_TESTS_TRAFFIC_LIGHT_H_
