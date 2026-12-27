#include "inventory.h"

// TODO: README의 설명대로 완성한다.
void Inventory::Add([[maybe_unused]] std::unique_ptr<Item> item) {}

std::unique_ptr<Item> Inventory::Take(
    [[maybe_unused]] const std::string& name) {
  return nullptr;
}

int Inventory::size() const { return 0; }
