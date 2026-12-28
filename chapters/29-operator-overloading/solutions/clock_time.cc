#include "clock_time.h"

#include <format>
#include <ostream>

std::ostream& operator<<(std::ostream& out, ClockTime time) {
  return out << std::format("{:02}:{:02}", time.hour, time.minute);
}
