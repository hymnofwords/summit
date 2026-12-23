#pragma once
#include <vector>

// Range add, range sum. The values array must not be empty.
// [region core]
struct RangeAddSum {
    int size;
    std::vector<long long> sum;   // sum[k]: true total of node k, its own note included
    std::vector<long long> pend;  // pend[k]: still to be given to node k's children

    explicit RangeAddSum(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())),
          sum(4 * values.size(), 0), pend(4 * values.size(), 0) {
        build(1, 0, size - 1, values);
    }

    void build(int k, int lo, int hi, const std::vector<long long>& values) {
        if (lo == hi) { sum[k] = values[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, values);
        build(2 * k + 1, mid + 1, hi, values);
        sum[k] = sum[2 * k] + sum[2 * k + 1];
    }
// [endregion]

// [region push]
    // Give v to every one of the len elements under node k.
    void apply(int k, int len, long long v) {
        sum[k] += v * len;  // its total is right at once
        pend[k] += v;       // its children will hear later
    }

    // Hand node k's waiting note to its two children.
    void push(int k, int lo, int mid, int hi) {
        if (pend[k] == 0) return;
        apply(2 * k, mid - lo + 1, pend[k]);
        apply(2 * k + 1, hi - mid, pend[k]);
        pend[k] = 0;
    }
// [endregion]

// [region update]
    // Add v to every element with index in [left, right].
    void add(int left, int right, long long v) { add(1, 0, size - 1, left, right, v); }

    void add(int k, int lo, int hi, int left, int right, long long v) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) {
            apply(k, hi - lo + 1, v);
            return;
        }
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);  // old notes go down before we go down
        add(2 * k, lo, mid, left, right, v);
        add(2 * k + 1, mid + 1, hi, left, right, v);
        sum[k] = sum[2 * k] + sum[2 * k + 1];
    }
// [endregion]

// [region query]
    // Sum of the elements with index in [left, right].
    long long query(int left, int right) { return query(1, 0, size - 1, left, right); }

    long long query(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return 0;
        if (left <= lo && hi <= right) return sum[k];
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        return query(2 * k, lo, mid, left, right) +
               query(2 * k + 1, mid + 1, hi, left, right);
    }
};
// [endregion]
