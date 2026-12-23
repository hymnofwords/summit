#pragma once
#include <climits>
#include <utility>
#include <vector>

// [region node]
// A link-cut tree over nodes 1..count. Node 0 means "nothing".
struct LinkCut {
    struct Node {
        int parent = 0;                   // splay parent, or the path's attaching vertex
        int child[2] = {0, 0};            // left = nearer the root, right = deeper
        bool flipped = false;             // the children still have to be reversed
        int value = INT_MIN, best = 0;    // best = node with the largest value in this splay subtree
        long long sum = 0;                // sum of values (nodes without a value count 0)
    };
    std::vector<Node> t;
    explicit LinkCut(int count) : t(count + 1) {
        for (int x = 1; x <= count; ++x) t[x].best = x;
    }
// [endregion]
// [region splay]
    bool is_top(int x) const {            // is x the root of its splay tree?
        int p = t[x].parent;
        return !p || (t[p].child[0] != x && t[p].child[1] != x);
    }
    void flip(int x) {
        if (!x) return;
        std::swap(t[x].child[0], t[x].child[1]);
        t[x].flipped = !t[x].flipped;
    }
    void push(int x) {
        if (!t[x].flipped) return;
        flip(t[x].child[0]);
        flip(t[x].child[1]);
        t[x].flipped = false;
    }
    void pull(int x) {
        Node& n = t[x];
        n.best = x;
        n.sum = n.value == INT_MIN ? 0 : n.value;
        for (int c : n.child) {
            if (!c) continue;
            n.sum += t[c].sum;
            if (t[t[c].best].value > t[n.best].value) n.best = t[c].best;
        }
    }
    void rotate(int x) {
        int p = t[x].parent, g = t[p].parent, d = t[p].child[1] == x;
        int moved = t[x].child[1 - d];
        if (!is_top(p)) t[g].child[t[g].child[1] == p] = x;
        t[x].parent = g;                  // a path-parent link is handed over unchanged
        t[p].child[d] = moved;
        if (moved) t[moved].parent = p;
        t[x].child[1 - d] = p;
        t[p].parent = x;
        pull(p);
        pull(x);
    }
    void splay(int x) {
        std::vector<int> above{x};        // flips are applied from the top downwards
        for (int y = x; !is_top(y); y = t[y].parent) above.push_back(t[y].parent);
        for (auto it = above.rbegin(); it != above.rend(); ++it) push(*it);
        while (!is_top(x)) {
            int p = t[x].parent;
            if (!is_top(p)) {
                int g = t[p].parent;
                bool same = (t[g].child[1] == p) == (t[p].child[1] == x);
                rotate(same ? p : x);
            }
            rotate(x);
        }
    }
// [endregion]
// [region access]
    // Makes the path from the tree's root down to x one splay tree, with x on top of it.
    void access(int x) {
        int below = 0;
        for (int y = x; y; y = t[y].parent) {
            splay(y);
            t[y].child[1] = below;        // drop the old deeper part, adopt the new one
            pull(y);
            below = y;
        }
        splay(x);
    }
// [endregion]
// [region root]
    void make_root(int x) {
        access(x);
        flip(x);                          // the path root..x now reads x..root
    }
    int find_root(int x) {
        access(x);
        push(x);
        while (t[x].child[0]) {
            x = t[x].child[0];
            push(x);
        }
        splay(x);                         // pays for the walk down
        return x;
    }
    bool connected(int u, int v) { return u == v || find_root(u) == find_root(v); }
// [endregion]
// [region linkcut]
    bool link(int u, int v) {             // false if it would close a cycle
        make_root(u);
        if (find_root(v) == u) return false;
        t[u].parent = v;                  // a path-parent link: v gains no child yet
        return true;
    }
    bool cut(int u, int v) {              // false if u and v are not joined directly
        make_root(u);
        access(v);
        push(u);
        if (u == v || t[v].child[0] != u || t[u].child[1]) return false;
        t[v].child[0] = 0;
        t[u].parent = 0;
        pull(v);
        return true;
    }
// [endregion]
// [region query]
    void set_value(int x, int value) {
        access(x);                        // x is on top, so nothing above it is stale
        t[x].value = value;
        pull(x);
    }
    // Puts the whole path u..v into one splay tree and returns its top. 0 if there is no path.
    int path(int u, int v) {
        make_root(u);
        if (find_root(v) != u) return 0;
        access(v);
        return v;
    }
};
// [endregion]
