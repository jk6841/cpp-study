#include "scope_log.h"

#include <cstddef>
#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<std::string> names;
  bool nested;  // true면 겹쳐서, false면 차례로 만든다.
  std::vector<std::string> expected;
};

void Nest(const std::vector<std::string>& names, std::size_t index,
          std::vector<std::string>& log) {
  if (index == names.size()) {
    return;
  }
  const ScopeLog scope{log, names[index]};
  Nest(names, index + 1, log);
}

std::string Join(const std::vector<std::string>& log) {
  std::string text;
  for (const std::string& line : log) {
    text += "[" + line + "]";
  }
  return text;
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, true, {}},
      {{"a"}, true, {"+a", "-a"}},
      {{"b"}, true, {"+b", "-b"}},
      {{"a", "b"}, true, {"+a", "+b", "-b", "-a"}},
      {{"b", "a"}, false, {"+b", "-b", "+a", "-a"}},
      {{"a", "a"}, true, {"+a", "+a", "-a", "-a"}},
      {{"a", "b", "c"}, false, {"+a", "-a", "+b", "-b", "+c", "-c"}},
      {{"c", "b", "a"}, true, {"+c", "+b", "+a", "-a", "-b", "-c"}},
      {{"x", "y", "z", "w"},
       false,
       {"+x", "-x", "+y", "-y", "+z", "-z", "+w", "-w"}},
      {{"main"}, true, {"+main", "-main"}},
      {{"main", "load"}, false, {"+main", "-main", "+load", "-load"}},
      {{"main", "load", "parse"},
       true,
       {"+main", "+load", "+parse", "-parse", "-load", "-main"}},
      {{"1", "2", "3", "4", "5"},
       false,
       {"+1", "-1", "+2", "-2", "+3", "-3", "+4", "-4", "+5", "-5"}},
      {{"same", "same", "same"},
       true,
       {"+same", "+same", "+same", "-same", "-same", "-same"}},
      {{""}, true, {"+", "-"}},
      {{"", "a"}, true, {"+", "+a", "-a", "-"}},
      {{"a b"}, true, {"+a b", "-a b"}},
      {{"file", "lock"}, true, {"+file", "+lock", "-lock", "-file"}},
      {{"db", "tx", "row"},
       false,
       {"+db", "-db", "+tx", "-tx", "+row", "-row"}},
      {{"a", "b", "c", "d", "e", "f", "g", "h"},
       true,
       {"+a", "+b", "+c", "+d", "+e", "+f", "+g", "+h", "-h", "-g", "-f", "-e",
        "-d", "-c", "-b", "-a"}}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::vector<std::string> log;
    if (test.nested) {
      Nest(test.names, 0, log);
    } else {
      for (const std::string& name : test.names) {
        const ScopeLog scope{log, name};
      }
    }
    if (log != test.expected) {
      std::cout << std::format("case {}: 기대 {}\n          실제 {}\n", number,
                               Join(test.expected), Join(log));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
