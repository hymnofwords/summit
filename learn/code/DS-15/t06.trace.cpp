#include <cstdio>
#include "seq.hpp"
#include "seg.hpp"
// Eight values; how each structure answers the same range sum after the same edit.
int main() {
    const long long a[] = {3, 1, 4, 1, 5, 9, 2, 6};
    SumTree seg(8);
    Sequence seq;
    for (int i = 0; i < 8; ++i) {
        seg.set(i, a[i]);
        seq.insert(i, a[i]);
    }
    auto row = [&](const char* what) {
        std::vector<long long> v;
        seq.collect(seq.root, v);
        std::printf("| %s | ", what);
        for (auto x : v) std::printf("%lld ", x);
        std::printf("| %lld | %lld |\n", seq.sum(2, 5), seg.sum(2, 5));
    };
    std::printf("| Event | True sequence | Treap sum of 2..5 | Segment tree sum of 2..5 |\n|---|---|---:|---:|\n");
    row("start");
    seg.set(3, 10);
    seq.erase(3);
    seq.insert(3, 10);
    row("set position 3 to 10");
    seq.reverse(1, 6);
    row("reverse 1..6 (segment tree cannot)");
    seq.insert(0, 8);
    row("insert 8 at the front (segment tree cannot)");
}
