#include <iostream>
#include <string>
#include <string_view>

// string_view는 복사하지 않고 character들을 보기만 한다.
void Print(std::string_view text) {
  std::cout << text << " (" << text.size() << "byte)\n";
}

int main() {
  const std::string name{"Ada Lovelace"};
  Print(name);
  Print("Grace");
  const std::string_view view{name};
  Print(view.substr(0, 3));
}
