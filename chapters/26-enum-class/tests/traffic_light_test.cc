#include "traffic_light.h"

#include <format>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  Light light;
  int steps;
  Light expected;
};

const char* Name(Light light) {
  switch (light) {
    case Light::kGreen:
      return "kGreen";
    case Light::kYellow:
      return "kYellow";
    case Light::kRed:
      return "kRed";
  }
  return "?";
}

}  // namespace

int main() {
  const std::vector<Args> cases{{Light::kGreen, 0, Light::kGreen},
                                {Light::kYellow, 0, Light::kYellow},
                                {Light::kRed, 0, Light::kRed},
                                {Light::kGreen, 1, Light::kYellow},
                                {Light::kYellow, 1, Light::kRed},
                                {Light::kRed, 1, Light::kGreen},
                                {Light::kGreen, 2, Light::kRed},
                                {Light::kYellow, 2, Light::kGreen},
                                {Light::kRed, 2, Light::kYellow},
                                {Light::kGreen, 3, Light::kGreen},
                                {Light::kYellow, 3, Light::kYellow},
                                {Light::kRed, 3, Light::kRed},
                                {Light::kGreen, 4, Light::kYellow},
                                {Light::kYellow, 5, Light::kGreen},
                                {Light::kRed, 7, Light::kGreen},
                                {Light::kGreen, 100, Light::kYellow},
                                {Light::kYellow, 100, Light::kRed},
                                {Light::kRed, 1000, Light::kGreen},
                                {Light::kYellow, 2147483647, Light::kRed},
                                {Light::kRed, 2147483646, Light::kRed}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const Light actual{After(test.light, test.steps)};
    if (actual != test.expected) {
      std::cout << std::format("case {} After({}, {}): 기대 {}, 실제 {}\n",
                               number, Name(test.light), test.steps,
                               Name(test.expected), Name(actual));
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
