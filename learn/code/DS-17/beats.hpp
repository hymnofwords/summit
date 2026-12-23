#pragma once
#include <algorithm>
#include <vector>

// chmin, chmax, add on ranges; sum, max, min of ranges. Values must stay well inside +-10^18.
struct Beats {
    static constexpr long long INF = 1LL << 62;
    // [region node]
    struct Node {
        long long sum, max1, max2, min1, min2, add;
        int maxc, minc, len;
    };
    // [endregion]
    int n;
    std::vector<Node> t;
    explicit Beats(const std::vector<long long>& a) : n(static_cast<int>(a.size())), t(4 * a.size()) { build(1, 0, n - 1, a); }

    void leaf(int k, long long v) { t[k] = {v, v, -INF, v, INF, 0, 1, 1, 1}; }
    void pull(int k) {
        const Node &a = t[2 * k], &b = t[2 * k + 1];
        Node& p = t[k];
        p.sum = a.sum + b.sum;
        p.len = a.len + b.len;
        p.add = 0;
        p.max1 = std::max(a.max1, b.max1);
        p.maxc = (a.max1 == p.max1 ? a.maxc : 0) + (b.max1 == p.max1 ? b.maxc : 0);
        p.max2 = std::max(a.max1 == p.max1 ? a.max2 : a.max1, b.max1 == p.max1 ? b.max2 : b.max1);
        p.min1 = std::min(a.min1, b.min1);
        p.minc = (a.min1 == p.min1 ? a.minc : 0) + (b.min1 == p.min1 ? b.minc : 0);
        p.min2 = std::min(a.min1 == p.min1 ? a.min2 : a.min1, b.min1 == p.min1 ? b.min2 : b.min1);
    }
    // [region applies]
    void applyAdd(int k, long long x) {
        Node& p = t[k];
        p.sum += x * p.len;
        p.max1 += x;
        p.min1 += x;
        if (p.max2 != -INF) p.max2 += x;
        if (p.min2 != INF) p.min2 += x;
        p.add += x;
    }
    void applyChmin(int k, long long v) {          // needs max2 < v < max1
        Node& p = t[k];
        p.sum -= (p.max1 - v) * p.maxc;
        if (p.min1 == p.max1) p.min1 = v;          // one distinct value
        else if (p.min2 == p.max1) p.min2 = v;     // two distinct values
        p.max1 = v;
    }
    void applyChmax(int k, long long v) {          // needs min1 < v < min2
        Node& p = t[k];
        p.sum += (v - p.min1) * p.minc;
        if (p.max1 == p.min1) p.max1 = v;
        else if (p.max2 == p.min1) p.max2 = v;
        p.min1 = v;
    }
    void push(int k) {
        for (int c : {2 * k, 2 * k + 1}) {
            if (t[k].add != 0) applyAdd(c, t[k].add);     // add first
            if (t[c].max1 > t[k].max1) applyChmin(c, t[k].max1);
            if (t[c].min1 < t[k].min1) applyChmax(c, t[k].min1);
        }
        t[k].add = 0;
    }
    // [endregion]
    void build(int k, int lo, int hi, const std::vector<long long>& a) {
        if (lo == hi) return leaf(k, a[lo]);
        int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, a);
        build(2 * k + 1, mid + 1, hi, a);
        pull(k);
    }
    // [region update]
    // op 1: chmin v, op 2: chmax v, op 3: add v
    void update(int op, int l, int r, long long v) { update(1, 0, n - 1, op, l, r, v); }
    void update(int k, int lo, int hi, int op, int l, int r, long long v) {
        if (r < lo || hi < l) return;
        if (op == 1 && t[k].max1 <= v) return;
        if (op == 2 && t[k].min1 >= v) return;
        if (l <= lo && hi <= r) {
            if (op == 1 && t[k].max2 < v) return applyChmin(k, v);
            if (op == 2 && t[k].min2 > v) return applyChmax(k, v);
            if (op == 3) return applyAdd(k, v);
        }
        push(k);
        int mid = (lo + hi) / 2;
        update(2 * k, lo, mid, op, l, r, v);
        update(2 * k + 1, mid + 1, hi, op, l, r, v);
        pull(k);
    }
    // [endregion]
    // op 4: sum, op 5: max, op 6: min
    long long query(int op, int l, int r) { return query(1, 0, n - 1, op, l, r); }
    long long query(int k, int lo, int hi, int op, int l, int r) {
        if (r < lo || hi < l) return op == 4 ? 0 : op == 5 ? -INF : INF;
        if (l <= lo && hi <= r) return op == 4 ? t[k].sum : op == 5 ? t[k].max1 : t[k].min1;
        push(k);
        int mid = (lo + hi) / 2;
        long long a = query(2 * k, lo, mid, op, l, r), b = query(2 * k + 1, mid + 1, hi, op, l, r);
        return op == 4 ? a + b : op == 5 ? std::max(a, b) : std::min(a, b);
    }
};
