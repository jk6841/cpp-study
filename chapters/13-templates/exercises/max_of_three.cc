#include "max_of_three.h"

// TODO: README의 설명대로 완성한다.
template <typename T>
T MaxOfThree(const T& a, [[maybe_unused]] const T& b,
             [[maybe_unused]] const T& c) {
  return a;
}

// 아래 줄은 고치지 않는다. test가 쓰는 type의 code를 만든다.
template int MaxOfThree(const int&, const int&, const int&);
template double MaxOfThree(const double&, const double&, const double&);
template std::string MaxOfThree(const std::string&, const std::string&,
                                const std::string&);
