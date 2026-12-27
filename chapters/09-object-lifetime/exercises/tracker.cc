#include "tracker.h"

// TODO: README의 설명대로 완성한다.
Tracker::Tracker(int& alive) : alive_{&alive} {}

Tracker::Tracker(const Tracker& other) : alive_{other.alive_} {}

Tracker::~Tracker() {}
