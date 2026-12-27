#include "share.h"

std::vector<std::shared_ptr<int>> Share(const std::shared_ptr<int>& value,
                                        int count) {
  std::vector<std::shared_ptr<int>> owners;
  for (int i{}; i < count; ++i) {
    owners.push_back(value);
  }
  return owners;
}
