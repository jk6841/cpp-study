#include "box.h"

// TODO: README의 설명대로 완성한다.
Box::Box([[maybe_unused]] int value) {}

Box::Box([[maybe_unused]] Box&& other) noexcept {}

Box& Box::operator=([[maybe_unused]] Box&& other) noexcept { return *this; }

Box::~Box() {}
