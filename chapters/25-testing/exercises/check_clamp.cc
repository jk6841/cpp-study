#include "check_clamp.h"

#include <vector>

// TODO: 확인하는 입력을 더해 잘못된 구현을 모두 찾아낸다.
bool CheckClamp(ClampFunction clamp) { return clamp(5, 0, 10) == 5; }
