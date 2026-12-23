#pragma once
#include <vector>

// One lazy tree for any (summary, merge, action) family. Array must not be empty.
// A policy P supplies: types S and F, and op, e, mapping, composition, id.
// [region tree]
template <class P>
struct LazyTree {
    using S = typename P::S;
    using F = typename P::F;
    int size;
    std::vector<S> val;
    std::vector<F> pend;

    explicit LazyTree(const std::vector<S>& leaves)
        : size(static_cast<int>(leaves.size())),
          val(4 * leaves.size(), P::e()), pend(4 * leaves.size(), P::id()) {
        build(1, 0, size - 1, leaves);
    }

    void build(int k, int lo, int hi, const std::vector<S>& leaves) {
        if (lo == hi) { val[k] = leaves[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, leaves);
        build(2 * k + 1, mid + 1, hi, leaves);
        val[k] = P::op(val[2 * k], val[2 * k + 1]);
    }

    void apply_node(int k, F f) {
        val[k] = P::mapping(f, val[k]);
        pend[k] = P::composition(f, pend[k]);  // f happens after what already waits
    }

    void push(int k) {
        apply_node(2 * k, pend[k]);
        apply_node(2 * k + 1, pend[k]);
        pend[k] = P::id();
    }
// [endregion]

// [region ops]
    void apply(int left, int right, F f) { apply(1, 0, size - 1, left, right, f); }
    S prod(int left, int right) { return prod(1, 0, size - 1, left, right); }

    void apply(int k, int lo, int hi, int left, int right, F f) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) { apply_node(k, f); return; }
        int mid = lo + (hi - lo) / 2;
        push(k);
        apply(2 * k, lo, mid, left, right, f);
        apply(2 * k + 1, mid + 1, hi, left, right, f);
        val[k] = P::op(val[2 * k], val[2 * k + 1]);
    }

    S prod(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return P::e();
        if (left <= lo && hi <= right) return val[k];
        int mid = lo + (hi - lo) / 2;
        push(k);
        return P::op(prod(2 * k, lo, mid, left, right),
                     prod(2 * k + 1, mid + 1, hi, left, right));
    }
};
// [endregion]

// [region policy]
// Range add and range assign, asking for sum, minimum and length together.
struct AssignAddPolicy {
    struct S {
        long long sum = 0;
        long long low = 4000000000000000000LL;  // larger than any real value
        long long len = 0;                      // length must live inside the summary
    };
    struct F {
        bool sets = false;
        long long value = 0;
        long long add = 0;
    };
    static S leaf(long long x) { return {x, x, 1}; }
    static S op(S a, S b) {
        return {a.sum + b.sum, a.low < b.low ? a.low : b.low, a.len + b.len};
    }
    static S e() { return {}; }
    static S mapping(F f, S x) {
        if (x.len == 0) return x;  // nothing to change in an empty block
        if (f.sets) x = {f.value * x.len, f.value, x.len};
        x.sum += f.add * x.len;
        x.low += f.add;
        return x;
    }
    static F composition(F newer, F older) {
        if (newer.sets) return newer;
        older.add += newer.add;
        return older;
    }
    static F id() { return {}; }
};
// [endregion]
