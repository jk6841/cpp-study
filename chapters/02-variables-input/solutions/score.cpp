#include <format>
#include <iostream>

int main() {
    int first{};
    int second{};
    int third{};
    std::cin >> first >> second >> third;

    const int total{first + second + third};
    const double average{static_cast<double>(total) / 3};

    std::cout << std::format("합계: {}\n", total);
    std::cout << std::format("평균: {:.2f}\n", average);
}
