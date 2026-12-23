#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

// Range "x -> x % m", point assignment, range sum.
struct ModTree {
    int n;
    std::vector<std::int64_t> sum, top;
    long long visits = 0;                            // only for measurements

    explicit ModTree(const std::vector<std::int64_t>& v) : n(int(v.size())), sum(4 * v.size()), top(4 * v.size()) { build(1, 0, n - 1, v); }

    void pull(int k) {
        sum[k] = sum[2 * k] + sum[2 * k + 1];
        top[k] = std::max(top[2 * k], top[2 * k + 1]);
    }
    void build(int k, int lo, int hi, const std::vector<std::int64_t>& v) {
        if (lo == hi) { sum[k] = top[k] = v[std::size_t(lo)]; return; }
        const int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, v);
        build(2 * k + 1, mid + 1, hi, v);
        pull(k);
    }

    // [region mod]
    void mod(int k, int lo, int hi, int l, int r, std::int64_t m) {
        if (r < lo || hi < l || top[k] < m) return;  // nothing here can change
        ++visits;
        if (lo == hi) {
            sum[k] %= m;
            top[k] = sum[k];
            return;
        }
        const int mid = (lo + hi) / 2;
        mod(2 * k, lo, mid, l, r, m);
        mod(2 * k + 1, mid + 1, hi, l, r, m);
        pull(k);
    }
    // [endregion]

    void set(int k, int lo, int hi, int i, std::int64_t v) {
        if (lo == hi) { sum[k] = top[k] = v; return; }
        const int mid = (lo + hi) / 2;
        if (i <= mid) set(2 * k, lo, mid, i, v);
        else set(2 * k + 1, mid + 1, hi, i, v);
        pull(k);
    }
    std::int64_t query(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return sum[k];
        const int mid = (lo + hi) / 2;
        return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
    }

    void mod(int l, int r, std::int64_t m) { mod(1, 0, n - 1, l, r, m); }
    void set(int i, std::int64_t v) { set(1, 0, n - 1, i, v); }
    std::int64_t query(int l, int r) const { return query(1, 0, n - 1, l, r); }
};
