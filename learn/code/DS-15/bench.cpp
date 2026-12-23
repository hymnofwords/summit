#include <chrono>
#include <cstdio>
#include <random>
#include "full.hpp"
#include "seg.hpp"
#include "seq.hpp"
// The same 200,000 point sets and 200,000 range sums on three structures.
int main() {
    const int n = 200000, q = 200000;
    auto run = [&](const char* name, size_t bytes, auto set, auto sum) {
        std::mt19937 rng(1);
        long long check = 0;
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < q; ++i) {
            set(static_cast<int>(rng() % n), static_cast<long long>(rng() % 1000));
            int l = static_cast<int>(rng() % n), r = static_cast<int>(rng() % n);
            if (l > r) std::swap(l, r);
            check += sum(l, r);
        }
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        std::printf("%-14s %7.0f ms  %3zu bytes per item  check %lld\n", name, ms, bytes, check);
    };
    SumTree seg(n);
    run("segment tree", 2 * sizeof(long long), [&](int i, long long x) { seg.set(i, x); },
        [&](int l, int r) { return seg.sum(l, r); });
    Sequence plain;
    for (int i = 0; i < n; ++i) plain.insert(plain.size(), 0);
    run("implicit treap", sizeof(Sequence::Node), [&](int i, long long x) { plain.with_range(i, i, [&](int m) { plain.t[m].val = plain.t[m].sum = x; }); },
        [&](int l, int r) { return plain.sum(l, r); });
    FullSequence full;
    for (int i = 0; i < n; ++i) full.insert(i, 0);
    std::vector<long long> now(n, 0);
    run("treap with all", sizeof(FullSequence::Node), [&](int i, long long x) { full.add(i, i, x - now[i]); now[i] = x; },
        [&](int l, int r) { return full.sum_min(l, r).first; });
}
