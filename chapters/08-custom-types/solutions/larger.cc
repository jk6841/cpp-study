#include "larger.h"

Rectangle Larger(const Rectangle& a, const Rectangle& b) {
  if (b.width * b.height > a.width * a.height) {
    return b;
  }
  return a;
}
