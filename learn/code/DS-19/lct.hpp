#pragma once
#include <utility>
#include <vector>
#include "fn.hpp"

// A changing forest with one booth per vertex (vertices 1..n). Sends x along a path, in order.
struct PathBooths {
    struct Node {
        int child[2] = {0, 0}, parent = 0;
        bool flipped = false;
        Fn self, fwd, bwd;                           // fwd: shallow to deep
    };
    std::vector<Node> t;

    explicit PathBooths(const std::vector<Fn>& booth) : t(booth.size() + 1) {
        for (std::size_t i = 0; i < booth.size(); ++i) t[i + 1].self = t[i + 1].fwd = t[i + 1].bwd = booth[i];
    }

    bool is_top(int x) const {
        const int p = t[x].parent;
        return p == 0 || (t[p].child[0] != x && t[p].child[1] != x);
    }
    void flip(int x) {
        if (!x) return;
        t[x].flipped = !t[x].flipped;
        std::swap(t[x].child[0], t[x].child[1]);
        std::swap(t[x].fwd, t[x].bwd);
    }
    void push(int x) {
        if (!t[x].flipped) return;
        flip(t[x].child[0]);
        flip(t[x].child[1]);
        t[x].flipped = false;
    }
    // [region pull]
    void pull(int x) {
        const Node& L = t[t[x].child[0]];             // node 0 holds the do-nothing booth
        const Node& R = t[t[x].child[1]];
        t[x].fwd = then(then(L.fwd, t[x].self), R.fwd);
        t[x].bwd = then(then(R.bwd, t[x].self), L.bwd);
    }
    // [endregion]
    void rotate(int x) {
        const int p = t[x].parent, g = t[p].parent;
        const int side = t[p].child[1] == x;
        const int mid = t[x].child[!side];
        if (!is_top(p)) t[g].child[t[g].child[1] == p] = x;
        t[x].parent = g;
        t[p].child[side] = mid;
        if (mid) t[mid].parent = p;
        t[x].child[!side] = p;
        t[p].parent = x;
        pull(p);
        pull(x);
    }
    void splay(int x) {
        std::vector<int> above{x};
        for (int y = x; !is_top(y); y = t[y].parent) above.push_back(t[y].parent);
        for (auto it = above.rbegin(); it != above.rend(); ++it) push(*it);
        while (!is_top(x)) {
            const int p = t[x].parent;
            if (!is_top(p)) rotate((t[t[p].parent].child[1] == p) == (t[p].child[1] == x) ? p : x);
            rotate(x);
        }
    }
    void access(int x) {
        int below = 0;
        for (int y = x; y; y = t[y].parent) {
            splay(y);
            t[y].child[1] = below;
            pull(y);
            below = y;
        }
        splay(x);
    }
    void make_root(int x) { access(x); flip(x); }
    int find_root(int x) {
        access(x);
        for (push(x); t[x].child[0]; push(x)) x = t[x].child[0];
        splay(x);
        return x;
    }

    // [region ops]
    bool link(int u, int v) {
        make_root(u);
        if (find_root(v) == u) return false;         // already connected
        t[u].parent = v;
        return true;
    }
    bool cut(int u, int v) {
        make_root(u);
        access(v);
        if (u == v || t[v].child[0] != u || t[u].child[1]) return false;   // not neighbours
        t[v].child[0] = 0;
        t[u].parent = 0;
        pull(v);
        return true;
    }
    void set(int u, const Fn& f) {
        access(u);                                   // u is on top, so nothing above is stale
        t[u].self = f;
        pull(u);
    }
    std::int64_t send(int u, int v, std::int64_t x) { // -1 if there is no path
        make_root(u);
        if (find_root(v) != u) return -1;
        access(v);
        return t[v].fwd(x);
    }
    // [endregion]
};
