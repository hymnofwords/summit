#pragma once
#include <vector>
#include "fn.hpp"

// [region node]
struct Node {
    std::int64_t len = 0, pos = 0;                   // number of items, sum of their indices
    std::int64_t sum = 0, sq = 0, wsum = 0;          // values, squares, index * value
    Fn tag;                                          // not yet given to the children
};
// [endregion]

// Range "x -> a*x+b" with three kinds of range totals. All indices 0-based, ranges inclusive.
struct AffineTree {
    int n;
    std::vector<Node> t;

    explicit AffineTree(const std::vector<std::int64_t>& v) : n(int(v.size())), t(4 * v.size()) { build(1, 0, n - 1, v); }

    // [region merge]
    static Node merge(const Node& x, const Node& y) {
        return {x.len + y.len, x.pos + y.pos, (x.sum + y.sum) % P, (x.sq + y.sq) % P, (x.wsum + y.wsum) % P, Fn{}};
    }
    // [endregion]

    // [region apply]
    void apply(int k, const Fn& f) {
        Node& d = t[k];
        const std::int64_t a = f.a, b = f.b;
        // sq and wsum first use the OLD sum, so update them before sum.
        d.sq = (a * a % P * d.sq + 2 * a % P * b % P * d.sum + b * b % P * (d.len % P)) % P;
        d.wsum = (a * d.wsum + b * (d.pos % P)) % P;
        d.sum = (a * d.sum + b * (d.len % P)) % P;
        d.tag = then(d.tag, f);                      // old memo first, new memo second
    }
    // [endregion]

    void push(int k) {
        apply(2 * k, t[k].tag);
        apply(2 * k + 1, t[k].tag);
        t[k].tag = Fn{};
    }

    void build(int k, int lo, int hi, const std::vector<std::int64_t>& v) {
        if (lo == hi) {
            const std::int64_t x = v[std::size_t(lo)] % P;
            t[k] = {1, lo, x, x * x % P, x * lo % P, Fn{}};
            return;
        }
        const int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, v);
        build(2 * k + 1, mid + 1, hi, v);
        t[k] = merge(t[2 * k], t[2 * k + 1]);
    }

    void update(int l, int r, const Fn& f) { update(1, 0, n - 1, l, r, f); }
    void update(int k, int lo, int hi, int l, int r, const Fn& f) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(k, f); return; }
        push(k);
        const int mid = (lo + hi) / 2;
        update(2 * k, lo, mid, l, r, f);
        update(2 * k + 1, mid + 1, hi, l, r, f);
        t[k] = merge(t[2 * k], t[2 * k + 1]);
    }

    Node query(int l, int r) { return query(1, 0, n - 1, l, r); }
    Node query(int k, int lo, int hi, int l, int r) {
        if (r < lo || hi < l) return Node{};
        if (l <= lo && hi <= r) return t[k];
        push(k);
        const int mid = (lo + hi) / 2;
        return merge(query(2 * k, lo, mid, l, r), query(2 * k + 1, mid + 1, hi, l, r));
    }
};
