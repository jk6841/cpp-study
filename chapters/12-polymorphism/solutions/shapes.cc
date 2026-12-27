#include "shapes.h"

Rectangle::Rectangle(int width, int height) : width_{width}, height_{height} {}

int Rectangle::Area() const { return width_ * height_; }

Triangle::Triangle(int base, int height) : base_{base}, height_{height} {}

int Triangle::Area() const { return base_ * height_ / 2; }
