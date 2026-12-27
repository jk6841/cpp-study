#pragma once
#include <cstdlib>
#include <iostream>
#include <source_location>

// NDEBUG에도 꺼지지 않는 간단한 검사 함수.
inline void check(bool ok,
                  std::source_location loc = std::source_location::current()) {
    if (ok) return;
    std::cerr << loc.file_name() << ':' << loc.line() << ": 검사 실패\n";
    std::exit(EXIT_FAILURE);
}
