#include <iostream>

// declaration: 이런 function이 있다고 먼저 알린다.
int Twice(int value);

int main() { std::cout << Twice(21) << '\n'; }

// definition: 실제 내용.
int Twice(int value) { return value * 2; }
