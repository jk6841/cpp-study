#include "traffic_light.h"

Light After(Light light, int steps) {
  const int next{(static_cast<int>(light) + steps % 3) % 3};
  return static_cast<Light>(next);
}
