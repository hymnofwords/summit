#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

struct Ask { int l, r, t, id; };
struct Change { int at, before, after; };

// Offline: count pairs i<j in [l, r] with equal values, when single values change between questions.
// Values must already be numbers 0..m-1.
inline std::vector<std::int64_t> mo_pairs(std::vector<int> a, int m, std::vector<Ask> asks,
                                          const std::vector<Change>& changes, int block = 0) {
    if (!block) block = std::max(1, int(std::pow(double(a.size()), 2.0 / 3.0)));
    std::sort(asks.begin(), asks.end(), [&](const Ask& x, const Ask& y) {
        if (x.l / block != y.l / block) return x.l < y.l;
        if (x.r / block != y.r / block) return x.r < y.r;
        return x.t < y.t;
    });
    std::vector<int> count(std::size_t(m), 0);
    std::vector<std::int64_t> out(asks.size());
    std::int64_t pairs = 0;
    int l = 0, r = -1, t = 0;                        // the window is empty, no change applied
    // [region moves]
    auto add = [&](int v) { pairs += count[v]++; };  // the newcomer pairs with each equal one
    auto drop = [&](int v) { pairs -= --count[v]; };
    auto rewrite = [&](int at, int v) {
        if (l <= at && at <= r) { drop(a[at]); add(v); }
        a[at] = v;
    };
    for (const Ask& q : asks) {
        while (t < q.t) { rewrite(changes[t].at, changes[t].after); ++t; }
        while (t > q.t) { --t; rewrite(changes[t].at, changes[t].before); }
        while (l > q.l) add(a[--l]);                 // grow before shrinking
        while (r < q.r) add(a[++r]);
        while (l < q.l) drop(a[l++]);
        while (r > q.r) drop(a[r--]);
        out[std::size_t(q.id)] = pairs;
    }
    // [endregion]
    return out;
}
