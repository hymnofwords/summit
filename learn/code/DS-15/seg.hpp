#pragma once
#include <vector>
// The bottom-up sum tree of DS-08: point set, range sum.
struct SumTree {
    int n;
    std::vector<long long> a;
    explicit SumTree(int size) : n(size), a(2 * size, 0) {}
    void set(int i, long long x) {
        for (a[i += n] = x; i > 1; i >>= 1) a[i >> 1] = a[i] + a[i ^ 1];
    }
    long long sum(int l, int r) const {  // inclusive
        long long s = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) s += a[l++];
            if (r & 1) s += a[--r];
        }
        return s;
    }
};
