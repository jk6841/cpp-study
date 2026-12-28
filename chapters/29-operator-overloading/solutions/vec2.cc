#include "vec2.h"

Vec2 operator+(Vec2 left, Vec2 right) {
  return {left.x + right.x, left.y + right.y};
}

Vec2 operator-(Vec2 left, Vec2 right) {
  return {left.x - right.x, left.y - right.y};
}

bool operator==(Vec2 left, Vec2 right) {
  return left.x == right.x && left.y == right.y;
}
