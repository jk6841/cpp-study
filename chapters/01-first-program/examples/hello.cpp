#include <iostream>

int main() {
    std::cout << "안녕, C++!\n";
    std::cout << "1 + 2";      // string 안은 글자 그대로 출력된다
    std::cout << " = ";
    std::cout << 1 + 2 << '\n'; // 따옴표가 없으면 계산한다
}
