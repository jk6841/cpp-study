export module greeting;

// export하지 않은 이름은 밖에서 보이지 않는다.
int Secret() { return 41; }

export int Answer() { return Secret() + 1; }
