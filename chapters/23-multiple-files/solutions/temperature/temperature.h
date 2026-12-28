#ifndef CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_TEMPERATURE_TEMPERATURE_H_
#define CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_TEMPERATURE_TEMPERATURE_H_

namespace temperature {

// 섭씨를 화씨로 바꾼다. 계산은 celsius * 9 / 5 + 32이고, 정수 나눗셈을 쓴다.
int ToFahrenheit(int celsius);

// 0도 이하이면 true.
bool IsFreezing(int celsius);

}  // namespace temperature

#endif  // CPP_STUDY_CHAPTERS_23_MULTIPLE_FILES_SOLUTIONS_TEMPERATURE_TEMPERATURE_H_
