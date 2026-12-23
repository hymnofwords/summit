#pragma once
#include <algorithm>
#include <climits>
#include <random>
#include <utility>
#include <vector>

// A treap of closed intervals, ordered by (lo, hi), that also knows the largest hi below.
struct IntervalTree {
    // [region node]
    struct Node {
        int lo = 0, hi = 0;
        int max_hi = INT_MIN;  // the added fact: the furthest right end in this subtree
        unsigned pri = 0;
        int left = 0, right = 0;
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{20261222};
    int root = 0;

    void pull(int v) { t[v].max_hi = std::max({t[v].hi, t[t[v].left].max_hi, t[t[v].right].max_hi}); }
    // [endregion]

    // {items before (lo, hi), items at or after it}
    std::pair<int, int> split(int v, std::pair<int, int> key) {
        if (v == 0) return {0, 0};
        if (std::pair{t[v].lo, t[v].hi} < key) {
            auto [a, b] = split(t[v].right, key);
            t[v].right = a;
            pull(v);
            return {v, b};
        }
        auto [a, b] = split(t[v].left, key);
        t[v].left = b;
        pull(v);
        return {a, v};
    }
    int merge(int a, int b) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (t[a].pri < t[b].pri) {
            t[a].right = merge(t[a].right, b);
            pull(a);
            return a;
        }
        t[b].left = merge(a, t[b].left);
        pull(b);
        return b;
    }

    void insert(int lo, int hi) {
        t.push_back({lo, hi, hi, static_cast<unsigned>(tickets()), 0, 0});
        int node = static_cast<int>(t.size()) - 1;
        auto [a, b] = split(root, {lo, hi});
        root = merge(merge(a, node), b);
    }
    // Removes one copy of [lo, hi], if there is one.
    bool erase(int lo, int hi) {
        bool found = false;
        root = erase_at(root, {lo, hi}, found);
        return found;
    }
    int erase_at(int v, std::pair<int, int> key, bool& found) {
        if (v == 0) return 0;
        std::pair<int, int> here{t[v].lo, t[v].hi};
        if (here == key) {
            found = true;
            return merge(t[v].left, t[v].right);
        }
        if (key < here) t[v].left = erase_at(t[v].left, key, found);
        else t[v].right = erase_at(t[v].right, key, found);
        pull(v);
        return v;
    }

    // [region search]
    // A node whose interval shares a point with [lo, hi], or 0 if there is none.
    int find_overlap(int lo, int hi) const {
        int v = root;
        while (v != 0 && (t[v].hi < lo || hi < t[v].lo)) {
            int l = t[v].left;
            // Go left only if something there reaches as far as lo.
            v = (l != 0 && t[l].max_hi >= lo) ? l : t[v].right;
        }
        return v;
    }
    // Appends every overlapping interval, in order of (lo, hi).
    void all_overlaps(int v, int lo, int hi, std::vector<std::pair<int, int>>& out) const {
        if (v == 0 || t[v].max_hi < lo) return;  // nothing here reaches lo
        all_overlaps(t[v].left, lo, hi, out);
        if (t[v].lo > hi) return;  // this one and all to the right start too late
        if (t[v].hi >= lo) out.emplace_back(t[v].lo, t[v].hi);
        all_overlaps(t[v].right, lo, hi, out);
    }
    // [endregion]
};
