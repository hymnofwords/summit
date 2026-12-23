#include <cstdio>
#include <string>
#include "chmin.hpp"
static std::string show(long long v) { return v == ChminNode::NONE ? "none" : std::to_string(v); }
static void walk(ChminTree& t, int k, int lo, int hi, int l, int r, long long v) {
    auto before = t.t[k];
    const char* act = r < lo || hi < l ? "break: outside" : before.max1 <= v ? "break: max <= v"
                      : (l <= lo && hi <= r && before.max2 < v) ? "tag: lower the maxima" : "go down";
    std::printf("| [%d,%d] | %lld | %s | %d | %s |\n", lo, hi, before.max1, show(before.max2).c_str(), before.cnt, act);
    if (r < lo || hi < l || before.max1 <= v) return;
    if (l <= lo && hi <= r && before.max2 < v) return t.apply(k, v);
    t.push(k);
    int mid = (lo + hi) / 2;
    walk(t, 2 * k, lo, mid, l, r, v);
    walk(t, 2 * k + 1, mid + 1, hi, l, r, v);
    t.pull(k);
}
int main() {
    ChminTree t({9, 9, 4, 8});
    for (long long v : {8LL, 5LL}) {
        std::printf("**chmin on [0,3] with v = %lld** (sum before %lld)\n\n", v, t.t[1].sum);
        std::printf("| Node | max | second | copies of max | Decision |\n|---|---:|---:|---:|---|\n");
        walk(t, 1, 0, 3, 0, 3, v);
        std::printf("\nSum after: %lld, maximum %lld.\n\n", t.t[1].sum, t.t[1].max1);
    }
}
