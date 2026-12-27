#include <format>
#include <iostream>

int main() {
    int age{20};
    const double height{172.5}; // const: 바꿀 수 없다
    const char grade{'A'};
    const bool passed{true};

    std::cout << std::format("나이 {}, 키 {}, 등급 {}, 합격 {}\n",
                             age, height, grade, passed);

    age = age + 1; // 변수의 값은 바꿀 수 있다
    std::cout << std::format("내년 나이 {}\n", age);

    std::cout << std::format("7 / 2 = {}\n", 7 / 2);     // 정수 나눗셈
    std::cout << std::format("7 % 2 = {}\n", 7 % 2);     // 나머지
    std::cout << std::format("7.0 / 2 = {}\n", 7.0 / 2); // 실수 나눗셈
}
