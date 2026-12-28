#include "category.h"

#include <string>

std::string Category([[maybe_unused]] std::string& text) { return "&"; }

std::string Category([[maybe_unused]] const std::string& text) {
  return "const&";
}

std::string Category([[maybe_unused]] std::string&& text) { return "&&"; }
