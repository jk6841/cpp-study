#include "category.h"

#include <format>
#include <string>
#include <utility>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  int kind;
  std::string value;
  std::string expected;
};

const char* const kNames[]{"name",
                           "const name",
                           "std::move(name)",
                           "std::string{...}",
                           "name + \"!\"",
                           "std::move(const name)",
                           "MakeText()",
                           "이름 있는 && reference",
                           "임시 object를 받은 const&"};

std::string MakeText() { return "made"; }

std::string Call(int kind, const std::string& value) {
  std::string name{value};
  const std::string fixed{value};
  std::string&& reference{std::string{value}};
  const std::string& view{std::string{value}};
  switch (kind) {
    case 0:
      return Category(name);
    case 1:
      return Category(fixed);
    case 2:
      return Category(std::move(name));
    case 3:
      return Category(std::string{value});
    case 4:
      return Category(name + "!");
    case 5:
      return Category(std::move(fixed));
    case 6:
      return Category(MakeText());
    case 7:
      return Category(reference);
    default:
      return Category(view);
  }
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {0, "a", "&"},  {1, "b", "const&"}, {2, "c", "&&"},
      {3, "d", "&&"}, {4, "e", "&&"},     {5, "f", "const&"},
      {6, "g", "&&"}, {7, "h", "&"},      {8, "i", "const&"},
      {0, "j", "&"},  {7, "k", "&"},      {5, "l", "const&"},
      {2, "m", "&&"}, {4, "n", "&&"},     {1, "o", "const&"},
      {6, "p", "&&"}, {3, "q", "&&"},     {8, "r", "const&"},
      {7, "s", "&"},  {5, "t", "const&"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string actual{Call(test.kind, test.value)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: {}: 기대 {}, 실제 {}\n", number,
                               kNames[test.kind], test.expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
