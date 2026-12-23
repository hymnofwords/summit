#include <cstdio>
#include "lichao.hpp"
static void dump(const SegmentLiChao& t, int k, long long l, long long r) {
    if (!k) return;
    if (t.t[k].used) std::printf("[%lld,%lld] holds y = %lldx + %lld; ", l, r, t.t[k].best.a, t.t[k].best.b);
    long long mid = l + (r - l) / 2;
    if (l < r) { dump(t, t.t[k].left, l, mid); dump(t, t.t[k].right, mid + 1, r); }
}
int main() {
    SegmentLiChao t(0, 7);
    struct S { long long a, b, l, r; } segs[3] = {{0, 6, 0, 7}, {1, 1, 2, 7}, {-2, 12, 1, 4}};
    std::printf("| Added | Stored lines afterwards |\n|---|---|\n");
    for (auto s : segs) {
        t.addSegment({s.a, s.b}, s.l, s.r);
        std::printf("| y = %lldx + %lld on [%lld,%lld] | ", s.a, s.b, s.l, s.r);
        dump(t, 1, 0, 7);
        std::printf("|\n");
    }
    std::printf("\n| x | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |\n|---|---:|---:|---:|---:|---:|---:|---:|---:|\n| lowest |");
    for (int x = 0; x <= 7; ++x) std::printf(" %lld |", *t.query(x));
    std::printf("\n");
}
