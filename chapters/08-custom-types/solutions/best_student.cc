#include "best_student.h"

std::string BestStudent(const std::vector<Student>& students) {
  if (students.empty()) {
    return "";
  }
  Student best{students[0]};
  for (const Student& student : students) {
    if (student.score > best.score) {
      best = student;
    }
  }
  return best.name;
}
