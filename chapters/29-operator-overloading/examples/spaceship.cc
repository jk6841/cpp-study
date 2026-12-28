#include <algorithm>
#include <compare>
#include <iostream>
#include <vector>

struct Version {
  int major;
  int minor;
  // member를 선언한 순서대로 비교하는 operator를 compiler가 만든다.
  auto operator<=>(const Version&) const = default;
};

int main() {
  std::vector<Version> versions{{2, 0}, {1, 5}, {1, 10}};
  std::sort(versions.begin(), versions.end());
  for (const Version& version : versions) {
    std::cout << version.major << '.' << version.minor << '\n';
  }
  std::cout << std::boolalpha << (versions[0] == Version{1, 5}) << '\n';
}
