#pragma once
#include <algorithm>
#include <vector>

// [region node]
struct ChminNode {
    long long sum = 0;
    long long max1 = 0;    // largest value in the segment
    long long max2 = NONE; // largest value strictly below max1
    int cnt = 0;           // how many places hold max1
    static constexpr long long NONE = -(1LL << 62);
};
// [endregion]

struct ChminTree {
    int n;
    std::vector<ChminNode> t;
    long long visits = 0;  // nodes entered by chmin, for measuring
    explicit ChminTree(const std::vector<long long>& a) : n(static_cast<int>(a.size())), t(4 * a.size()) { build(1, 0, n - 1, a); }

    // [region pull]
    void pull(int k) {
        const ChminNode &a = t[2 * k], &b = t[2 * k + 1];
        ChminNode& p = t[k];
        p.sum = a.sum + b.sum;
        p.max1 = std::max(a.max1, b.max1);
        p.cnt = (a.max1 == p.max1 ? a.cnt : 0) + (b.max1 == p.max1 ? b.cnt : 0);
        p.max2 = std::max(a.max1 == p.max1 ? a.max2 : a.max1,
                          b.max1 == p.max1 ? b.max2 : b.max1);
    }
    // [endregion]
    // [region apply]
    // Lower every copy of the maximum to v. Only legal when max2 < v < max1.
    void apply(int k, long long v) {
        t[k].sum -= (t[k].max1 - v) * t[k].cnt;
        t[k].max1 = v;
    }
    void push(int k) {
        for (int c : {2 * k, 2 * k + 1})
            if (t[c].max1 > t[k].max1) apply(c, t[k].max1);
    }
    // [endregion]
    void build(int k, int lo, int hi, const std::vector<long long>& a) {
        if (lo == hi) {
            t[k] = {a[lo], a[lo], ChminNode::NONE, 1};
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, a);
        build(2 * k + 1, mid + 1, hi, a);
        pull(k);
    }
    // [region chmin]
    void chmin(int l, int r, long long v) { chmin(1, 0, n - 1, l, r, v); }
    void chmin(int k, int lo, int hi, int l, int r, long long v) {
        ++visits;
        if (r < lo || hi < l || t[k].max1 <= v) return;   // break: nothing to do
        if (l <= lo && hi <= r && t[k].max2 < v) {        // tag: only the maximum moves
            apply(k, v);
            return;
        }
        push(k);
        int mid = (lo + hi) / 2;
        chmin(2 * k, lo, mid, l, r, v);
        chmin(2 * k + 1, mid + 1, hi, l, r, v);
        pull(k);
    }
    // [endregion]
    long long sum(int l, int r) { return sum(1, 0, n - 1, l, r); }
    long long sum(int k, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return t[k].sum;
        push(k);
        int mid = (lo + hi) / 2;
        return sum(2 * k, lo, mid, l, r) + sum(2 * k + 1, mid + 1, hi, l, r);
    }
    long long max(int l, int r) { return max(1, 0, n - 1, l, r); }
    long long max(int k, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return ChminNode::NONE;
        if (l <= lo && hi <= r) return t[k].max1;
        push(k);
        int mid = (lo + hi) / 2;
        return std::max(max(2 * k, lo, mid, l, r), max(2 * k + 1, mid + 1, hi, l, r));
    }
};
