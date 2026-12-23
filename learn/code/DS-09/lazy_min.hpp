#pragma once
#include <algorithm>
#include <limits>
#include <vector>

// Range add, range minimum. The values array must not be empty.
// [region core]
struct RangeAddMin {
    static constexpr long long none = std::numeric_limits<long long>::max();
    int size;
    std::vector<long long> low, pend;

    explicit RangeAddMin(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())),
          low(4 * values.size(), 0), pend(4 * values.size(), 0) {
        build(1, 0, size - 1, values);
    }

    void build(int k, int lo, int hi, const std::vector<long long>& values) {
        if (lo == hi) { low[k] = values[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, values);
        build(2 * k + 1, mid + 1, hi, values);
        low[k] = std::min(low[2 * k], low[2 * k + 1]);
    }

    // Adding v to everyone moves the minimum by v, whatever the length.
    void apply(int k, long long v) { low[k] += v; pend[k] += v; }

    void push(int k) {
        if (pend[k] == 0) return;
        apply(2 * k, pend[k]);
        apply(2 * k + 1, pend[k]);
        pend[k] = 0;
    }
// [endregion]

// [region ops]
    void add(int left, int right, long long v) { add(1, 0, size - 1, left, right, v); }
    long long query(int left, int right) { return query(1, 0, size - 1, left, right); }

    void add(int k, int lo, int hi, int left, int right, long long v) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) { apply(k, v); return; }
        int mid = lo + (hi - lo) / 2;
        push(k);
        add(2 * k, lo, mid, left, right, v);
        add(2 * k + 1, mid + 1, hi, left, right, v);
        low[k] = std::min(low[2 * k], low[2 * k + 1]);
    }

    long long query(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return none;
        if (left <= lo && hi <= right) return low[k];
        int mid = lo + (hi - lo) / 2;
        push(k);
        return std::min(query(2 * k, lo, mid, left, right),
                        query(2 * k + 1, mid + 1, hi, left, right));
    }
};
// [endregion]
