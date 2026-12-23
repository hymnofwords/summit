#pragma once
#include <limits>
#include <vector>

// Range add; report the minimum and how many times it occurs. Array must not be empty.
// [region merge]
struct Best {
    long long low = std::numeric_limits<long long>::max();  // the empty answer
    long long count = 0;
};

inline Best merge(Best a, Best b) {
    if (a.low < b.low) return a;
    if (b.low < a.low) return b;
    return {a.low, a.count + b.count};  // a tie: both sides' copies count
}
// [endregion]

// [region tree]
struct MinCountTree {
    int size;
    std::vector<Best> best;
    std::vector<long long> pend;

    explicit MinCountTree(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())),
          best(4 * values.size()), pend(4 * values.size(), 0) {
        build(1, 0, size - 1, values);
    }

    void build(int k, int lo, int hi, const std::vector<long long>& values) {
        if (lo == hi) { best[k] = {values[lo], 1}; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, values);
        build(2 * k + 1, mid + 1, hi, values);
        best[k] = merge(best[2 * k], best[2 * k + 1]);
    }

    // Everyone moves by v, so the same people are smallest: the count stays.
    void apply(int k, long long v) { best[k].low += v; pend[k] += v; }

    void push(int k) {
        if (pend[k] == 0) return;
        apply(2 * k, pend[k]);
        apply(2 * k + 1, pend[k]);
        pend[k] = 0;
    }

    void add(int left, int right, long long v) { add(1, 0, size - 1, left, right, v); }
    Best query(int left, int right) { return query(1, 0, size - 1, left, right); }

    void add(int k, int lo, int hi, int left, int right, long long v) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) { apply(k, v); return; }
        int mid = lo + (hi - lo) / 2;
        push(k);
        add(2 * k, lo, mid, left, right, v);
        add(2 * k + 1, mid + 1, hi, left, right, v);
        best[k] = merge(best[2 * k], best[2 * k + 1]);
    }

    Best query(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return {};
        if (left <= lo && hi <= right) return best[k];
        int mid = lo + (hi - lo) / 2;
        push(k);
        return merge(query(2 * k, lo, mid, left, right),
                     query(2 * k + 1, mid + 1, hi, left, right));
    }
};
// [endregion]
