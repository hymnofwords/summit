#pragma once
#include <vector>
#include <set>
#include <memory>
#include <algorithm>
using I64 = long long;
// [region tour]
struct Tour {
    std::vector<int> tin, tout, parent, order;
    explicit Tour(const std::vector<std::vector<int>>& g, int root = 0)
        : tin(g.size()), tout(g.size()), parent(g.size(), -1) {
        struct Frame { int u, next; };
        std::vector<Frame> stack;
        tin[root] = 0;
        order.push_back(root);
        stack.push_back({root, 0});
        while (!stack.empty()) {
            auto& f = stack.back();
            int u = f.u;
            if (f.next == static_cast<int>(g[u].size())) {
                tout[u] = static_cast<int>(order.size());
                stack.pop_back();
                continue;
            }
            int v = g[u][f.next++];
            if (v == parent[u]) continue;
            parent[v] = u;
            tin[v] = static_cast<int>(order.size());
            order.push_back(v);
            stack.push_back({v, 0});
        }
    }
    bool ancestor(int u, int v) const {
        return tin[u] <= tin[v] && tin[v] < tout[u];
    }
};
// [endregion]
// [region flatten]
std::vector<I64> flatten(const Tour& t, const std::vector<I64>& value) {
    std::vector<I64> a(value.size());
    for (int u : t.order) a[t.tin[u]] = value[u];
    return a;
}
// [endregion]
// [region bit]
struct BIT {
    std::vector<I64> bit;
    explicit BIT(int n) : bit(n + 1) {}
    void add(int i, I64 delta) {
        for (++i; i < static_cast<int>(bit.size()); i += i & -i)
            bit[i] += delta;
    }
    I64 prefix(int r) const {
        I64 sum = 0;
        for (; r > 0; r -= r & -r) sum += bit[r];
        return sum;
    }
    I64 range(int l, int r) const { return prefix(r) - prefix(l); }
};
// [endregion]
// [region subtree]
struct SubtreeSums {
    const Tour& t;
    std::vector<I64> value;
    BIT b;
    SubtreeSums(const Tour& tour, const std::vector<I64>& a)
        : t(tour), value(a), b(static_cast<int>(a.size())) {
        for (int u : t.order) b.add(t.tin[u], value[u]);
    }
    void assign(int u, I64 x) {
        b.add(t.tin[u], x - value[u]);
        value[u] = x;
    }
    I64 query(int u) const { return b.range(t.tin[u], t.tout[u]); }
};
// [endregion]
// [region paths]
struct PathSums {
    const Tour& t;
    std::vector<I64> value;
    BIT b;
    void change(int u, I64 delta) {
        b.add(t.tin[u], delta);
        b.add(t.tout[u], -delta);
    }
    PathSums(const Tour& tour, const std::vector<I64>& a)
        : t(tour), value(a), b(static_cast<int>(a.size())) {
        for (int u : t.order) change(u, value[u]);
    }
    void assign(int u, I64 x) {
        change(u, x - value[u]);
        value[u] = x;
    }
    I64 query(int u) const { return b.prefix(t.tin[u] + 1); }
};
// [endregion]
// [region colours]
std::vector<int> distinct_colours(const Tour& t, const std::vector<I64>& colour) {
    int n = static_cast<int>(colour.size());
    std::vector<std::unique_ptr<std::set<I64>>> bag(n);
    std::vector<int> answer(n);
    for (int i = n - 1; i >= 0; --i) {
        int u = t.order[i];
        if (!bag[u]) bag[u] = std::make_unique<std::set<I64>>();
        bag[u]->insert(colour[u]);
        answer[u] = static_cast<int>(bag[u]->size());
        int p = t.parent[u];
        if (p == -1) continue;
        if (!bag[p]) bag[p] = std::make_unique<std::set<I64>>();
        if (bag[p]->size() < bag[u]->size()) bag[p].swap(bag[u]);
        bag[p]->insert(bag[u]->begin(), bag[u]->end());
        bag[u].reset();
    }
    return answer;
}
// [endregion]
