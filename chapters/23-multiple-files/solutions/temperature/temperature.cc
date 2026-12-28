#include "temperature.h"

namespace temperature {

int ToFahrenheit(int celsius) { return celsius * 9 / 5 + 32; }

bool IsFreezing(int celsius) { return celsius <= 0; }

}  // namespace temperature
