#include "command.h"

#include <optional>
#include <string>

std::optional<Command> ParseCommand(const std::string& text) {
  if (text == "start") {
    return Command::kStart;
  }
  if (text == "stop") {
    return Command::kStop;
  }
  if (text == "pause") {
    return Command::kPause;
  }
  return std::nullopt;
}
