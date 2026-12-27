#include <format>
#include <iostream>

int main() {
    int birth_year{};
    int this_year{};

    std::cout << "태어난 해와 올해를 입력하세요: ";
    std::cin >> birth_year >> this_year; // 공백이나 Enter로 구분한다

    const int age{this_year - birth_year};
    std::cout << std::format("올해 {}살이 됩니다.\n", age);
}
