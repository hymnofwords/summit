#pragma once
#include <vector>

// Add first, first+step, first+2*step, ... along [left, right]; ask range sums.
// The array must not be empty.
// [region apply]
struct ProgressionTree {
    struct Node {
        long long sum = 0;
        long long first = 0;  // still to add at the node's left end
        long long step = 0;   // extra for each position further right
    };
    int size;
    std::vector<Node> t;

    explicit ProgressionTree(const std::vector<long long>& values)
        : size(static_cast<int>(values.size())), t(4 * values.size()) {
        build(1, 0, size - 1, values);
    }

    void apply(int k, long long len, long long first, long long step) {
        t[k].sum += first * len + step * (len * (len - 1) / 2);
        t[k].first += first;  // two progressions add term by term
        t[k].step += step;
    }

    void push(int k, int lo, int mid, int hi) {
        if (t[k].first == 0 && t[k].step == 0) return;
        long long left_len = mid - lo + 1;
        apply(2 * k, left_len, t[k].first, t[k].step);
        // The right child starts left_len places further along the progression.
        apply(2 * k + 1, hi - mid, t[k].first + t[k].step * left_len, t[k].step);
        t[k].first = t[k].step = 0;
    }
// [endregion]

    void build(int k, int lo, int hi, const std::vector<long long>& values) {
        if (lo == hi) { t[k].sum = values[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(2 * k, lo, mid, values);
        build(2 * k + 1, mid + 1, hi, values);
        t[k].sum = t[2 * k].sum + t[2 * k + 1].sum;
    }

// [region ops]
    void add(int left, int right, long long first, long long step) {
        add(1, 0, size - 1, left, right, first, step);
    }
    long long query(int left, int right) { return query(1, 0, size - 1, left, right); }

    void add(int k, int lo, int hi, int left, int right, long long first, long long step) {
        if (right < lo || hi < left) return;
        if (left <= lo && hi <= right) {
            apply(k, hi - lo + 1, first + step * (lo - left), step);  // term number lo-left
            return;
        }
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        add(2 * k, lo, mid, left, right, first, step);
        add(2 * k + 1, mid + 1, hi, left, right, first, step);
        t[k].sum = t[2 * k].sum + t[2 * k + 1].sum;
    }

    long long query(int k, int lo, int hi, int left, int right) {
        if (right < lo || hi < left) return 0;
        if (left <= lo && hi <= right) return t[k].sum;
        int mid = lo + (hi - lo) / 2;
        push(k, lo, mid, hi);
        return query(2 * k, lo, mid, left, right) + query(2 * k + 1, mid + 1, hi, left, right);
    }
};
// [endregion]
