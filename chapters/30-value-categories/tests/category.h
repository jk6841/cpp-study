#ifndef CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_CATEGORY_H_
#define CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_CATEGORY_H_

#include <string>

// 어떤 parameter로 받았는지를 돌려준다. "&", "const&", "&&" 중 하나.
std::string Category(std::string& text);
std::string Category(const std::string& text);
std::string Category(std::string&& text);

#endif  // CPP_STUDY_CHAPTERS_30_VALUE_CATEGORIES_TESTS_CATEGORY_H_
