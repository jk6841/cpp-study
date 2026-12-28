#include "command.h"

#include <format>
#include <optional>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string text;
  std::optional<Command> expected;
};

const char* Name(std::optional<Command> command) {
  if (!command.has_value()) {
    return "nullopt";
  }
  switch (*command) {
    case Command::kStart:
      return "kStart";
    case Command::kStop:
      return "kStop";
    case Command::kPause:
      return "kPause";
  }
  return "?";
}

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"start", Command::kStart}, {"stop", Command::kStop},
      {"pause", Command::kPause}, {"", std::nullopt},
      {"Start", std::nullopt},    {"STOP", std::nullopt},
      {"Pause", std::nullopt},    {"star", std::nullopt},
      {"starts", std::nullopt},   {" start", std::nullopt},
      {"stop ", std::nullopt},    {"go", std::nullopt},
      {"paus", std::nullopt},     {"pausee", std::nullopt},
      {"st op", std::nullopt},    {"startstop", std::nullopt},
      {"s", std::nullopt},        {"quit", std::nullopt},
      {"pauses", std::nullopt},   {"stat", std::nullopt}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::optional<Command> actual{ParseCommand(test.text)};
    if (actual != test.expected) {
      std::cout << std::format(
          "case {} ParseCommand(\"{}\"): 기대 {}, 실제 {}\n", number, test.text,
          Name(test.expected), Name(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
