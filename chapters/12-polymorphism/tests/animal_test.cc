#include "animal.h"

#include <format>
#include <memory>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::string name;
  bool is_dog;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {"Bori", true},     {"Nabi", false},
      {"Rex", true},      {"Tom", false},
      {"A", true},        {"", false},
      {"Mr. Bean", true}, {"Coco", false},
      {"Choco", true},    {"Max", false},
      {"Luna", true},     {"Milo", false},
      {"Bella", true},    {"Leo", false},
      {"Zoe", true},      {"K9", false},
      {"Dog", true},      {"Cat", false},
      {"says", true},     {"Very Long Name Here", false}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    std::unique_ptr<Animal> animal;
    if (test.is_dog) {
      animal = std::make_unique<Dog>(test.name);
    } else {
      animal = std::make_unique<Cat>(test.name);
    }
    const std::string expected{test.name +
                               (test.is_dog ? " says woof" : " says meow")};
    const std::string actual{animal->Introduce()};
    if (actual != expected) {
      std::cout << std::format("case {}: 기대 \"{}\", 실제 \"{}\"\n", number,
                               expected, actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
