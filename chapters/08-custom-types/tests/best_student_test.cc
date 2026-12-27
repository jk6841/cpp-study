#include "best_student.h"

#include <format>
#include <string>
#include <vector>

#include "run_cases.h"

namespace {

struct Args {
  std::vector<Student> students;
  std::string expected;
};

}  // namespace

int main() {
  const std::vector<Args> cases{
      {{}, ""},
      {{{"Ada", 90}}, "Ada"},
      {{{"Ada", 0}}, "Ada"},
      {{{"Ada", 90}, {"Bob", 80}}, "Ada"},
      {{{"Ada", 80}, {"Bob", 90}}, "Bob"},
      {{{"Ada", 90}, {"Bob", 90}}, "Ada"},
      {{{"Ada", 0}, {"Bob", 0}}, "Ada"},
      {{{"Ada", 1}, {"Bob", 2}, {"Cho", 3}}, "Cho"},
      {{{"Ada", 3}, {"Bob", 2}, {"Cho", 1}}, "Ada"},
      {{{"Ada", 1}, {"Bob", 3}, {"Cho", 2}}, "Bob"},
      {{{"Ada", 5}, {"Bob", 7}, {"Cho", 7}}, "Bob"},
      {{{"Ada", 100}, {"Bob", 100}, {"Cho", 100}}, "Ada"},
      {{{"Ada", 99}, {"Bob", 100}}, "Bob"},
      {{{"Kim", 50}, {"Lee", 50}, {"Park", 51}}, "Park"},
      {{{"A", 1}, {"B", 1}, {"C", 1}, {"D", 2}}, "D"},
      {{{"A", 2}, {"B", 1}, {"C", 1}, {"D", 1}}, "A"},
      {{{"Zed", 10}, {"Amy", 20}}, "Amy"},
      {{{"Amy", 20}, {"Zed", 10}}, "Amy"},
      {{{"X", -5}, {"Y", -3}}, "Y"},
      {{{"Grace Hopper", 97}, {"Alan", 96}}, "Grace Hopper"}};
  int failures{};
  int number{1};
  for (const Args& test : cases) {
    const std::string actual{BestStudent(test.students)};
    if (actual != test.expected) {
      std::cout << std::format("case {}: 학생 {}명: 기대 \"{}\", 실제 \"{}\"\n",
                               number, test.students.size(), test.expected,
                               actual);
      ++failures;
    }
    ++number;
  }
  return Report(cases.size(), failures);
}
