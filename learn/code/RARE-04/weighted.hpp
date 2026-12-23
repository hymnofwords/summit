#pragma once
#include <utility>
#include <vector>

// [region weighted]
// result[k] is the largest total weight of a k-item set that both tests accept.
template <class Test1, class Test2>
std::vector<long long> best_by_size(const std::vector<long long>& w, Test1 ok1, Test2 ok2) {
    int n = (int)w.size();
    std::vector<char> in(n, 0);
    std::vector<long long> result{0};
    auto fits = [&](auto& ok, int x, int drop) {
        if (drop >= 0) in[drop] = 0;
        in[x] = 1;
        bool answer = ok(in);
        in[x] = 0;
        if (drop >= 0) in[drop] = 1;
        return answer;
    };
    while (true) {
        std::vector<std::vector<int>> next(n);    // the exchange graph
        for (int y = 0; y < n; ++y)
            for (int x = 0; x < n; ++x) {
                if (!in[y] || in[x]) continue;
                if (fits(ok1, x, y)) next[y].push_back(x);
                if (fits(ok2, x, y)) next[x].push_back(y);
            }
        // Cost of a path: weight lost, then number of items on it.
        using Cost = std::pair<long long, int>;
        const Cost none{(long long)4e18, 0};
        auto price = [&](int v) { return in[v] ? w[v] : -w[v]; };
        std::vector<Cost> dist(n, none);
        std::vector<int> from(n, -1);
        for (int x = 0; x < n; ++x)
            if (!in[x] && fits(ok1, x, -1)) dist[x] = {price(x), 1};
        for (bool changed = true; changed;) {     // Bellman-Ford
            changed = false;
            for (int u = 0; u < n; ++u) {
                if (dist[u] == none) continue;
                for (int v : next[u]) {
                    Cost c{dist[u].first + price(v), dist[u].second + 1};
                    if (c < dist[v]) dist[v] = c, from[v] = u, changed = true;
                }
            }
        }
        int end = -1;
        for (int x = 0; x < n; ++x)
            if (!in[x] && dist[x] != none && fits(ok2, x, -1) && (end < 0 || dist[x] < dist[end])) end = x;
        if (end < 0) return result;
        result.push_back(result.back() - dist[end].first);
        for (int v = end; v >= 0; v = from[v]) in[v] ^= 1;
    }
}
// [endregion]
