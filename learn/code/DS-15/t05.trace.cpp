#include <cstdio>
#include "interval.hpp"
int main() {
    IntervalTree s;
    const int lo[] = {15, 5, 25, 1, 10, 20, 30}, hi[] = {18, 8, 27, 12, 11, 22, 33};
    const unsigned p[] = {10, 20, 25, 50, 40, 30, 60};
    for (int i = 0; i < 7; ++i) {
        s.t.push_back({lo[i], hi[i], hi[i], p[i], 0, 0});
        int node = static_cast<int>(s.t.size()) - 1;
        auto [a, b] = s.split(s.root, {lo[i], hi[i]});
        s.root = s.merge(s.merge(a, node), b);
    }
    auto walk = [&](int a, int b) {
        std::printf("**Query [%d, %d].**\n\n| Node | max_hi | Overlaps? | Left child's max_hi | Move |\n|---|---:|---|---:|---|\n", a, b);
        for (int v = s.root;;) {
            if (v == 0) {
                std::printf("\nThe walk fell off the tree, so nothing overlaps.\n\n");
                return;
            }
            bool hit = s.t[v].lo <= b && a <= s.t[v].hi;
            int l = s.t[v].left;
            char left[16] = "none";
            if (l) std::snprintf(left, sizeof left, "%d", s.t[l].max_hi);
            bool go_left = l && s.t[l].max_hi >= a;
            std::printf("| [%d, %d] | %d | %s | %s | %s |\n", s.t[v].lo, s.t[v].hi, s.t[v].max_hi, hit ? "yes" : "no", left,
                        hit ? "stop" : go_left ? "go left" : "go right");
            if (hit) {
                std::printf("\nFound [%d, %d].\n\n", s.t[v].lo, s.t[v].hi);
                return;
            }
            v = go_left ? l : s.t[v].right;
        }
    };
    walk(9, 9);
    walk(23, 24);
}
