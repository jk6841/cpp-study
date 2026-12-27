#include <format>
#include <fstream>
#include <iostream>
#include <random>
#include <string>

int main() {
  std::mt19937 engine{42};  // seed가 같으면 같은 순서다.
  std::uniform_int_distribution<int> die{1, 6};

  {
    std::ofstream out{"dice.txt"};
    for (int i{}; i < 3; ++i) {
      out << die(engine) << '\n';
    }
  }  // 여기서 파일이 닫힌다.

  std::ifstream in{"dice.txt"};
  std::string line;
  while (std::getline(in, line)) {
    std::cout << std::format("{}\n", line);
  }
}
