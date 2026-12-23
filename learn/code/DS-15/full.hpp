#pragma once
#include <algorithm>
#include <climits>
#include <random>
#include <utility>
#include <vector>

// Insert, erase, reverse, add-to-range, range sum and range minimum, all O(log n) expected.
struct FullSequence {
    // [region node]
    struct Node {
        long long val = 0, sum = 0, low = LLONG_MAX, add = 0;
        unsigned pri = 0;
        int size = 0, left = 0, right = 0;
        bool flip = false;
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{20261222};
    int root = 0;

    // Records "add d to everything here"; val, sum and low are right at once.
    void apply(int v, long long d) {
        if (v == 0) return;
        t[v].val += d;
        t[v].sum += d * t[v].size;
        t[v].low += d;
        t[v].add += d;  // still owed to the children
    }
    void push(int v) {
        if (v == 0) return;
        if (t[v].flip) {
            std::swap(t[v].left, t[v].right);
            if (t[v].left) t[t[v].left].flip ^= true;
            if (t[v].right) t[t[v].right].flip ^= true;
            t[v].flip = false;
        }
        if (t[v].add != 0) {
            apply(t[v].left, t[v].add);
            apply(t[v].right, t[v].add);
            t[v].add = 0;
        }
    }
    void pull(int v) {
        const Node& a = t[t[v].left];
        const Node& b = t[t[v].right];
        t[v].size = 1 + a.size + b.size;
        t[v].sum = t[v].val + a.sum + b.sum;
        t[v].low = std::min({t[v].val, a.low, b.low});
    }
    // [endregion]

    std::pair<int, int> split(int v, int k) {
        if (v == 0) return {0, 0};
        push(v);
        int before = t[t[v].left].size;
        if (before < k) {
            auto [a, b] = split(t[v].right, k - before - 1);
            t[v].right = a;
            pull(v);
            return {v, b};
        }
        auto [a, b] = split(t[v].left, k);
        t[v].left = b;
        pull(v);
        return {a, v};
    }
    int merge(int a, int b) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (t[a].pri < t[b].pri) {
            push(a);
            t[a].right = merge(t[a].right, b);
            pull(a);
            return a;
        }
        push(b);
        t[b].left = merge(a, t[b].left);
        pull(b);
        return b;
    }

    int size() const { return t[root].size; }
    void insert(int pos, long long x) {
        t.push_back({x, x, x, 0, static_cast<unsigned>(tickets()), 1, 0, 0, false});
        int node = static_cast<int>(t.size()) - 1;
        auto [a, b] = split(root, pos);
        root = merge(merge(a, node), b);
    }
    // [region ops]
    // Cuts out l..r, hands the piece to f, and glues everything back.
    template <class F>
    void with_range(int l, int r, F f) {
        auto [a, rest] = split(root, l);
        auto [mid, b] = split(rest, r - l + 1);
        int kept = f(mid);
        root = merge(merge(a, kept), b);
    }
    void erase(int l, int r) {
        with_range(l, r, [](int) { return 0; });
    }
    void reverse(int l, int r) {
        with_range(l, r, [&](int m) {
            if (m) t[m].flip ^= true;
            return m;
        });
    }
    void add(int l, int r, long long d) {
        with_range(l, r, [&](int m) {
            apply(m, d);
            return m;
        });
    }
    std::pair<long long, long long> sum_min(int l, int r) {
        std::pair<long long, long long> out{0, LLONG_MAX};
        with_range(l, r, [&](int m) {
            out = {t[m].sum, t[m].low};
            return m;
        });
        return out;
    }
    // [endregion]
};
