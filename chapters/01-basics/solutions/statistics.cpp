#include <vector>

#include "check.hpp"

struct Stats {
    int min{};
    int max{};
    double mean{};
};

// values는 비어 있지 않다고 가정한다.
Stats summarize(const std::vector<int>& values) {
    int min{values.front()};
    int max{values.front()};
    long long sum{0};
    for (const int v : values) {
        if (v < min) min = v;
        if (v > max) max = v;
        sum += v;
    }
    const auto mean =
        static_cast<double>(sum) / static_cast<double>(values.size());
    return {.min = min, .max = max, .mean = mean};
}

int main() {
    const auto s = summarize({4, -2, 7, 1});
    check(s.min == -2);
    check(s.max == 7);
    check(s.mean == 2.5);

    const auto one = summarize({5});
    check(one.min == 5 && one.max == 5 && one.mean == 5.0);
}
