#pragma once
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

// [region stats]
// Each statistic offers add(value), remove(value) and value(). Values are in [0, V).
struct Distinct {
    std::vector<int> count;
    long long kinds = 0;
    explicit Distinct(int v) : count(v, 0) {}
    void add(int x) { if (count[x]++ == 0) ++kinds; }
    void remove(int x) { if (--count[x] == 0) --kinds; }
    long long value() const { return kinds; }
};
struct EqualPairs {
    std::vector<int> count;
    long long pairs = 0;
    explicit EqualPairs(int v) : count(v, 0) {}
    void add(int x) { pairs += count[x]++; }      // the newcomer pairs with every twin
    void remove(int x) { pairs -= --count[x]; }   // and takes those pairs away again
    long long value() const { return pairs; }
};
struct ExactlyTwice {
    std::vector<int> count;
    long long good = 0;
    explicit ExactlyTwice(int v) : count(v, 0) {}
    void step(int x, int by) {
        good -= count[x] == 2;
        count[x] += by;
        good += count[x] == 2;
    }
    void add(int x) { step(x, 1); }
    void remove(int x) { step(x, -1); }
    long long value() const { return good; }
};
// [endregion]

// [region solve]
struct Query { int l, r, t, id; };                 // window [l, r] after the first t changes

// changes[i] = {position, new value}. Returns one answer per query, in id order.
template <class Stat>
std::vector<long long> mo_with_updates(std::vector<int> a, std::vector<std::pair<int, int>> changes,
                                       std::vector<Query> queries, Stat stat, int block) {
    std::sort(queries.begin(), queries.end(), [block](const Query& x, const Query& y) {
        if (x.l / block != y.l / block) return x.l / block < y.l / block;
        if (x.r / block != y.r / block) return x.r / block < y.r / block;
        return x.t < y.t;
    });
    int l = 0, r = -1, t = 0;                      // empty window, no changes applied
    auto flip = [&](int i) {                       // apply change i, or undo it
        auto& [pos, other] = changes[i];
        if (l <= pos && pos <= r) {
            stat.remove(a[pos]);
            stat.add(other);
        }
        std::swap(a[pos], other);                  // 'other' now holds the value we replaced
    };
    std::vector<long long> answer(queries.size());
    for (const Query& q : queries) {
        while (t < q.t) flip(t++);
        while (t > q.t) flip(--t);
        while (l > q.l) stat.add(a[--l]);
        while (r < q.r) stat.add(a[++r]);
        while (l < q.l) stat.remove(a[l++]);
        while (r > q.r) stat.remove(a[r--]);
        answer[q.id] = stat.value();
    }
    return answer;
}
// [endregion]

inline int two_thirds_block(int n) { return std::max(1, static_cast<int>(std::llround(std::cbrt(1.0 * n * n)))); }
