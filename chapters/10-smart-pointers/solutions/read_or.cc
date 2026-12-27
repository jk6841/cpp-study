#include "read_or.h"

int ReadOr(const std::weak_ptr<int>& weak, int fallback) {
  const std::shared_ptr<int> owner{weak.lock()};
  if (owner == nullptr) {
    return fallback;
  }
  return *owner;
}
