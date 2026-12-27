#include "tracker.h"

Tracker::Tracker(int& alive) : alive_{&alive} { ++*alive_; }

Tracker::Tracker(const Tracker& other) : alive_{other.alive_} { ++*alive_; }

Tracker::~Tracker() { --*alive_; }
