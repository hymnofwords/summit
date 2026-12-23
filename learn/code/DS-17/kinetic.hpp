#pragma once
#include <algorithm>
#include <vector>

// Maximum of a[i] * now + b[i] over a range, while now only moves forward.
struct KineticMax {
    struct Line {
        long long a, b;
    };
    static constexpr long long NEVER = 1LL << 62;
    // [region node]
    struct Node {
        Line top{0, 0};        // the line that is highest right now
        long long melt = NEVER; // first later time when some winner below changes
    };
    // [endregion]
    int n;
    long long now = 0;
    long long rebuilt = 0;     // inner nodes recomputed by heat, for measuring
    std::vector<Node> t;
    explicit KineticMax(const std::vector<Line>& lines) : n(static_cast<int>(lines.size())), t(4 * lines.size()) { build(1, 0, n - 1, lines); }

    // [region pull]
    void pull(int k) {
        Line p = t[2 * k].top, q = t[2 * k + 1].top;
        long long pv = p.a * now + p.b, qv = q.a * now + q.b;
        if (qv > pv || (qv == pv && q.a > p.a)) std::swap(p, q);   // p wins; ties: steeper
        long long melt = std::min(t[2 * k].melt, t[2 * k + 1].melt);
        if (q.a > p.a) {
            // first integer time at which q is strictly above p
            long long when = (p.b - q.b) / (q.a - p.a) + 1;
            melt = std::min(melt, when);
        }
        t[k] = {p, melt};
    }
    // [endregion]
    void build(int k, int lo, int hi, const std::vector<Line>& lines) {
        if (lo == hi) {
            t[k] = {lines[lo], NEVER};
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, lines);
        build(2 * k + 1, mid + 1, hi, lines);
        pull(k);
    }
    // [region heat]
    void advance(long long time) {          // time >= now
        now = time;
        heat(1);
    }
    void heat(int k) {
        if (t[k].melt > now) return;        // nothing below has changed hands
        ++rebuilt;
        heat(2 * k);
        heat(2 * k + 1);
        pull(k);
    }
    // [endregion]
    void set(int pos, Line line) { set(1, 0, n - 1, pos, line); }
    void set(int k, int lo, int hi, int pos, Line line) {
        if (lo == hi) {
            t[k] = {line, NEVER};
            return;
        }
        int mid = (lo + hi) / 2;
        if (pos <= mid) set(2 * k, lo, mid, pos, line);
        else set(2 * k + 1, mid + 1, hi, pos, line);
        pull(k);
    }
    long long max(int l, int r) const { return max(1, 0, n - 1, l, r); }
    long long max(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return -NEVER;
        if (l <= lo && hi <= r) return t[k].top.a * now + t[k].top.b;
        int mid = (lo + hi) / 2;
        return std::max(max(2 * k, lo, mid, l, r), max(2 * k + 1, mid + 1, hi, l, r));
    }
};
