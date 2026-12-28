#ifndef CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_FIRST_WORD_H_
#define CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_FIRST_WORD_H_

#include <string_view>

// text에서 첫 단어를 돌려준다. 단어는 space ' '로 나뉜다.
// 앞의 space는 건너뛴다. 단어가 없으면 빈 string_view를 돌려준다.
std::string_view FirstWord(std::string_view text);

#endif  // CPP_STUDY_CHAPTERS_27_STRING_VIEW_SPAN_TESTS_FIRST_WORD_H_
