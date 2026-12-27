#include <format>
#include <iostream>

int main() {
    int first{};
    int second{};
    int third{};
    std::cin >> first >> second >> third;

    // TODO: score.expected처럼 합계와 평균(소수점 아래 2자리)을 출력한다.
    std::cout << std::format("{} {} {}\n", first, second, third);
}
