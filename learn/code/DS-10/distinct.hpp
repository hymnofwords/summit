#pragma once
#include <algorithm>
#include <map>
#include <numeric>
#include <utility>
#include <vector>

// [region bit]
struct Fenwick {                        // 1-indexed inside, 0-indexed outside
    std::vector<long long> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}
    void add(int i, long long d) {
        for (++i; i < static_cast<int>(t.size()); i += i & -i) t[i] += d;
    }
    long long prefix(int i) const {     // sum of the first i positions
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};
// [endregion]

// [region offline]
// How many different values does each inclusive range [l, r] hold?
inline std::vector<long long> countDistinct(const std::vector<int>& a,
                                            const std::vector<std::pair<int, int>>& queries) {
    int n = static_cast<int>(a.size()), q = static_cast<int>(queries.size());
    std::vector<int> order(q);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int x, int y) { return queries[x].second < queries[y].second; });

    Fenwick marks(n);                     // 1 at the latest copy of each value seen so far
    std::map<int, int> last;              // value -> index of that latest copy
    std::vector<long long> answer(q);
    int next = 0;                         // first array index not yet read
    for (int id : order) {
        auto [l, r] = queries[id];
        for (; next <= r; ++next) {
            auto found = last.find(a[next]);
            if (found != last.end()) marks.add(found->second, -1);   // old copy loses its mark
            marks.add(next, 1);
            last[a[next]] = next;
        }
        answer[id] = marks.prefix(r + 1) - marks.prefix(l);
    }
    return answer;
}
// [endregion]
