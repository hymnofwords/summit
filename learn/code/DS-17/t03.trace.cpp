#include <cstdio>
#include "twod.hpp"
int main() {
    std::vector<std::pair<long long, long long>> pts{{10, 70}, {30, 20}, {30, 90}, {80, 50}};
    OfflineBit2 t(pts);
    std::printf("| Outer index | x ranks covered | y values it may ever hold |\n|---:|---|---|\n");
    for (size_t i = 1; i < t.ys.size(); ++i) {
        std::printf("| %zu | %zu to %zu | ", i, i - (i & -i) + 1, i);
        for (auto y : t.ys[i]) std::printf("%lld ", y);
        std::printf("|\n");
    }
    long long w[4] = {4, 1, 2, 8};
    for (int i = 0; i < 4; ++i) t.add(pts[i].first, pts[i].second, w[i]);
    std::printf("\n| Question | Answer |\n|---|---:|\n");
    std::printf("| x <= 30 and y <= 70 | %lld |\n| x <= 100 and y <= 100 | %lld |\n", t.below(30, 70), t.below(100, 100));
    std::printf("| 20 <= x <= 90, 30 <= y <= 95 | %lld |\n", t.sum(20, 30, 90, 95));
}
