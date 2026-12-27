#ifndef CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_SUM_FILE_H_
#define CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_SUM_FILE_H_

#include <string>

// 파일 안의 정수(공백이나 newline으로 구분)를 모두 더한다.
// 파일을 열 수 없으면 -1.
int SumFile(const std::string& path);

#endif  // CPP_STUDY_CHAPTERS_18_UTILITIES_TESTS_SUM_FILE_H_
