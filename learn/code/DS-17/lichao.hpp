#pragma once
#include <algorithm>
#include <optional>
#include <vector>

// Minimum over lines and line segments at integer x in [lo, hi].
struct SegmentLiChao {
    struct Line {
        long long a, b;
        long long at(long long x) const { return a * x + b; }
    };
    struct Node {
        Line best{0, 0};
        bool used = false;
        int left = 0, right = 0;
    };
    long long lo, hi;
    std::vector<Node> t;
    SegmentLiChao(long long lo_, long long hi_) : lo(lo_), hi(hi_), t(2) {}

    int child(int k, bool right) {
        int c = right ? t[k].right : t[k].left;
        if (c == 0) {
            c = static_cast<int>(t.size());
            t.push_back({});
            (right ? t[k].right : t[k].left) = c;
        }
        return c;
    }
    // [region down]
    // The usual Li Chao insert, for a line that covers the whole of [l, r].
    void down(int k, long long l, long long r, Line f) {
        while (true) {
            if (!t[k].used) {
                t[k].best = f;
                t[k].used = true;
                return;
            }
            long long mid = l + (r - l) / 2;
            if (f.at(mid) < t[k].best.at(mid)) std::swap(f, t[k].best);
            if (l == r) return;
            if (f.at(l) < t[k].best.at(l)) { k = child(k, false); r = mid; }
            else if (f.at(r) < t[k].best.at(r)) { k = child(k, true); l = mid + 1; }
            else return;
        }
    }
    // [endregion]
    // [region segment]
    void addSegment(Line f, long long from, long long to) { segment(1, lo, hi, f, from, to); }
    void segment(int k, long long l, long long r, Line f, long long from, long long to) {
        if (to < l || r < from) return;
        if (from <= l && r <= to) return down(k, l, r, f);   // whole node: compete here
        long long mid = l + (r - l) / 2;
        if (from <= mid) segment(child(k, false), l, mid, f, from, to);
        if (to > mid) segment(child(k, true), mid + 1, r, f, from, to);
    }
    // [endregion]
    // [region query]
    std::optional<long long> query(long long x) const {
        std::optional<long long> answer;
        int k = 1;
        long long l = lo, r = hi;
        while (k != 0) {
            if (t[k].used) {
                long long v = t[k].best.at(x);
                if (!answer || v < *answer) answer = v;
            }
            if (l == r) break;
            long long mid = l + (r - l) / 2;
            if (x <= mid) { k = t[k].left; r = mid; }
            else { k = t[k].right; l = mid + 1; }
        }
        return answer;
    }
    // [endregion]
};
