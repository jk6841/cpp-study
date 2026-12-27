#include "grade.h"

char Grade(int score) {
  if (score < 0 || score > 100) {
    return '?';
  }

  if (score >= 90) {
    return 'A';
  } else if (score >= 80) {
    return 'B';
  } else if (score >= 70) {
    return 'C';
  } else if (score >= 60) {
    return 'D';
  }
  return 'F';
}
