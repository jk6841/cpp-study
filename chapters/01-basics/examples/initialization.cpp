#include <iostream>
#include <vector>

#include "check.hpp"

struct Point {
    int x{};
    int y{};
};

int main() {
    int count{3};          // 중괄호 초기화: 축소 변환을 허용하지 않는다
    // int bad{3.5};       // 주석을 풀면 컴파일 오류
    auto ratio = 0.5;      // double로 추론
    constexpr int size{4}; // 컴파일 타임 상수

    Point p{.x = 1, .y = 2}; // C++20 지정 초기화

    std::vector<int> a(3, 7); // {7, 7, 7}
    std::vector<int> b{3, 7}; // {3, 7}

    std::cout << count << ' ' << ratio << ' ' << size << ' '
              << p.x << ',' << p.y << '\n';

    check(a.size() == 3);
    check(b.size() == 2);
}
