#pragma once
#include <algorithm>
#include <vector>

// [region sum]
// Point add, range sum, first prefix reaching k, over positions 0 .. size-1.
struct SparseSum {
    struct Node {
        long long sum = 0;
        int left = 0, right = 0;           // 0 = no child: that half is all zeros
    };
    long long size;
    std::vector<Node> t;
    explicit SparseSum(long long size_) : size(size_), t(2) {}  // 0 = null, 1 = root

    int child(int k, bool right) {         // create on demand
        int c = right ? t[k].right : t[k].left;
        if (c == 0) {
            c = static_cast<int>(t.size());
            t.push_back({});               // may move the whole array
            (right ? t[k].right : t[k].left) = c;
        }
        return c;
    }
    void add(long long pos, long long v) {
        int k = 1;
        long long lo = 0, hi = size - 1;
        while (true) {
            t[k].sum += v;
            if (lo == hi) return;
            long long mid = lo + (hi - lo) / 2;
            if (pos <= mid) { k = child(k, false); hi = mid; }
            else { k = child(k, true); lo = mid + 1; }
        }
    }
    long long sum(long long l, long long r) const { return sum(1, 0, size - 1, l, r); }
    long long sum(int k, long long lo, long long hi, long long l, long long r) const {
        if (k == 0 || r < lo || hi < l) return 0;       // reading never creates
        if (l <= lo && hi <= r) return t[k].sum;
        long long mid = lo + (hi - lo) / 2;
        return sum(t[k].left, lo, mid, l, r) + sum(t[k].right, mid + 1, hi, l, r);
    }
    // Smallest position whose prefix sum reaches k; -1 if the total is smaller. Values >= 0.
    long long first(long long need) const {
        if (need > t[1].sum) return -1;
        int k = 1;
        long long lo = 0, hi = size - 1;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2, onLeft = t[t[k].left].sum;
            if (need <= onLeft) { k = t[k].left; hi = mid; }
            else { need -= onLeft; k = t[k].right; lo = mid + 1; }
        }
        return lo;
    }
};
// [endregion]

// [region cover]
// Paint a range on or off; count painted positions. Lazy tags on a tree built on demand.
struct SparseCover {
    struct Node {
        long long on = 0;
        int left = 0, right = 0;
        int tag = -1;                      // -1 none, 0 all off, 1 all on
    };
    long long size;
    std::vector<Node> t;
    explicit SparseCover(long long size_) : size(size_), t(2) {}

    void apply(int k, long long len, int value) {
        t[k].on = value ? len : 0;
        t[k].tag = value;
    }
    void push(int k, long long leftLen, long long rightLen) {
        if (t[k].left == 0) { t[k].left = static_cast<int>(t.size()); t.push_back({}); }
        if (t[k].right == 0) { t[k].right = static_cast<int>(t.size()); t.push_back({}); }
        if (t[k].tag != -1) {
            apply(t[k].left, leftLen, t[k].tag);
            apply(t[k].right, rightLen, t[k].tag);
            t[k].tag = -1;
        }
    }
    void paint(long long l, long long r, int value) { paint(1, 0, size - 1, l, r, value); }
    void paint(int k, long long lo, long long hi, long long l, long long r, int value) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) return apply(k, hi - lo + 1, value);
        long long mid = lo + (hi - lo) / 2;
        push(k, mid - lo + 1, hi - mid);
        paint(t[k].left, lo, mid, l, r, value);
        paint(t[k].right, mid + 1, hi, l, r, value);
        t[k].on = t[t[k].left].on + t[t[k].right].on;
    }
    long long count(long long l, long long r) const { return count(1, 0, size - 1, l, r); }
    long long count(int k, long long lo, long long hi, long long l, long long r) const {
        if (k == 0 || r < lo || hi < l) return 0;
        long long overlap = std::min(r, hi) - std::max(l, lo) + 1;
        if (t[k].tag != -1) return t[k].tag ? overlap : 0;   // the tag answers for the whole block
        if (l <= lo && hi <= r) return t[k].on;
        long long mid = lo + (hi - lo) / 2;
        return count(t[k].left, lo, mid, l, r) + count(t[k].right, mid + 1, hi, l, r);
    }
};
// [endregion]
