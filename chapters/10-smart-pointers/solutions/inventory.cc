#include "inventory.h"

#include <utility>

void Inventory::Add(std::unique_ptr<Item> item) {
  if (item != nullptr) {
    items_.push_back(std::move(item));
  }
}

std::unique_ptr<Item> Inventory::Take(const std::string& name) {
  for (auto it{items_.begin()}; it != items_.end(); ++it) {
    if ((*it)->name == name) {
      std::unique_ptr<Item> taken{std::move(*it)};
      items_.erase(it);
      return taken;
    }
  }
  return nullptr;
}

int Inventory::size() const { return static_cast<int>(items_.size()); }
