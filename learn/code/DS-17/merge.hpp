#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// [region node]
// One tree per vertex, over colours 0 .. colours-1, all nodes in one pool. 0 = empty tree.
struct ColourForest {
    struct Node {
        int left = 0, right = 0;
        int best = 0;      // largest count of a single colour in this block
        int colour = 0;    // smallest colour with that count
        int kinds = 0;     // colours present
    };
    int colours;
    std::vector<Node> t;
    long long overlaps = 0;            // merge calls where both sides existed
    explicit ColourForest(int c) : colours(c), t(1) {}

    void pull(int k) {
        const Node &a = t[t[k].left], &b = t[t[k].right];
        const Node& w = b.best > a.best ? b : a;      // ties keep the left, smaller colour
        t[k].best = w.best;
        t[k].colour = w.colour;
        t[k].kinds = a.kinds + b.kinds;
    }
    // [endregion]
    // [region single]
    int single(int colour) { return single(0, colours - 1, colour); }
    int single(int lo, int hi, int colour) {
        int k = static_cast<int>(t.size());
        t.push_back({});
        if (lo == hi) {
            t[k] = {0, 0, 1, colour, 1};
            return k;
        }
        int mid = (lo + hi) / 2;
        if (colour <= mid) { int c = single(lo, mid, colour); t[k].left = c; }
        else { int c = single(mid + 1, hi, colour); t[k].right = c; }
        pull(k);
        return k;
    }
    // [endregion]
    // [region merge]
    // Pour tree b into tree a. Tree b must not be used again.
    int merge(int a, int b) { return merge(a, b, 0, colours - 1); }
    int merge(int a, int b, int lo, int hi) {
        if (a == 0) return b;
        if (b == 0) return a;
        ++overlaps;
        if (lo == hi) {
            t[a].best += t[b].best;            // same colour on both sides
            return a;
        }
        int mid = (lo + hi) / 2;
        t[a].left = merge(t[a].left, t[b].left, lo, mid);
        t[a].right = merge(t[a].right, t[b].right, mid + 1, hi);
        pull(a);
        return a;
    }
    // [endregion]
};

struct Answer {
    int colour, count, kinds;
};

// [region solve]
// For every vertex of a tree rooted at 0: the commonest colour in its subtree.
inline std::vector<Answer> subtreeColours(const std::vector<int>& colour, const std::vector<std::vector<int>>& adj, int colours) {
    int n = static_cast<int>(colour.size());
    std::vector<int> order{0}, parent(n, -1), root(n);
    for (size_t i = 0; i < order.size(); ++i)          // breadth-first: parents before children
        for (int w : adj[order[i]])
            if (w != parent[order[i]]) {
                parent[w] = order[i];
                order.push_back(w);
            }
    ColourForest forest(colours);
    for (int v = 0; v < n; ++v) root[v] = forest.single(colour[v]);
    std::vector<Answer> answer(n);
    for (int i = n - 1; i >= 0; --i) {                 // children before parents
        int v = order[i];
        const auto& top = forest.t[root[v]];
        answer[v] = {top.colour, top.best, top.kinds};   // read before the tree is given away
        if (parent[v] >= 0) root[parent[v]] = forest.merge(root[parent[v]], root[v]);
    }
    return answer;
}
// [endregion]
