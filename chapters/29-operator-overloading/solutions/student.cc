#include "student.h"

bool operator<(const Student& a, const Student& b) {
  if (a.score != b.score) {
    return a.score > b.score;
  }
  return a.name < b.name;
}
