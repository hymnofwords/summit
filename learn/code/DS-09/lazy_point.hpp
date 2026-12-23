#pragma once
#include <cstddef>
#include <vector>

// Range add, read one element. Notes stay where they are written.
// [region tags]
struct RangeAddPoint {
    int size;
    std::vector<long long> base;  // the starting values
    std::vector<long long> note;  // note[k]: "add this to everyone under node k"

    explicit RangeAddPoint(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())), base(values),
          note(4 * values.size(), 0) {}

    // Add v to every element with index in [left, right].
    void add(int left, int right, long long v) { add(1, 0, size - 1, left, right, v); }

    void add(int k, int lo, int hi, int left, int right, long long v) {
        if (right < lo || hi < left) return;       // nobody here is asked for
        if (left <= lo && hi <= right) {           // the whole team: leave one note
            note[k] += v;
            return;
        }
        int mid = lo + (hi - lo) / 2;
        add(2 * k, lo, mid, left, right, v);
        add(2 * k + 1, mid + 1, hi, left, right, v);
    }

    // The value of element i: its start plus every note above it.
    long long get(int i) const {
        long long total = base[static_cast<std::size_t>(i)];
        int k = 1, lo = 0, hi = size - 1;
        while (true) {
            total += note[k];
            if (lo == hi) return total;
            int mid = lo + (hi - lo) / 2;
            if (i <= mid) { k = 2 * k; hi = mid; }
            else { k = 2 * k + 1; lo = mid + 1; }
        }
    }
};
// [endregion]
