#include <vector>

#include "check.hpp"

struct Stats {
    int min{};
    int max{};
    double mean{};
};

// values는 비어 있지 않다고 가정한다.
Stats summarize(const std::vector<int>& values) {
    // TODO: 범위 기반 for로 최솟값, 최댓값, 평균을 구한다.
    (void)values;
    return {};
}

int main() {
    const auto s = summarize({4, -2, 7, 1});
    check(s.min == -2);
    check(s.max == 7);
    check(s.mean == 2.5);

    const auto one = summarize({5});
    check(one.min == 5 && one.max == 5 && one.mean == 5.0);
}
