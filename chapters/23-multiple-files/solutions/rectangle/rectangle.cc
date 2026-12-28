#include "rectangle.h"

Rectangle::Rectangle(int width, int height) : width_{width}, height_{height} {}

int Rectangle::Area() const { return width_ * height_; }

int Rectangle::Perimeter() const { return 2 * (width_ + height_); }

bool Rectangle::IsSquare() const { return width_ == height_; }
