#include <chrono>
#include <cstdio>
#include <random>
#include "lazy_sum.hpp"
int main() {
    const int n = 200000, q = 20000;
    std::mt19937 rng(1);
    std::vector<long long> a(n, 1), b = a;
    struct Op { int type, l, r; };
    std::vector<Op> ops(q);
    for (auto& o : ops) {
        o = {static_cast<int>(rng() % 2), static_cast<int>(rng() % n), static_cast<int>(rng() % n)};
        if (o.l > o.r) std::swap(o.l, o.r);
    }
    auto now = [] { return std::chrono::steady_clock::now(); };
    auto t0 = now();
    long long x = 0, y = 0;
    for (auto o : ops)
        for (int i = o.l; i <= o.r; ++i) { if (o.type == 0) a[i] += 1; else x += a[i]; }
    auto t1 = now();
    RangeAddSum s(b);
    for (auto o : ops) { if (o.type == 0) s.add(o.l, o.r, 1); else y += s.query(o.l, o.r); }
    auto t2 = now();
    std::printf("same=%d brute=%.3f lazy=%.4f\n", x == y, std::chrono::duration<double>(t1 - t0).count(), std::chrono::duration<double>(t2 - t1).count());
}
