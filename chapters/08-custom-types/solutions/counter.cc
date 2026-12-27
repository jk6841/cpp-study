#include "counter.h"

void Counter::Increment() { ++value_; }

void Counter::Decrement() {
  if (value_ > 0) {
    --value_;
  }
}

void Counter::Reset() { value_ = 0; }

int Counter::value() const { return value_; }
