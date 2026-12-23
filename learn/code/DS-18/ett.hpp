#pragma once
#include <map>
#include <utility>
#include <vector>

// [region node]
// Euler tour trees. Each tree is one sequence: a "loop" item per vertex, two arc items per edge.
struct EulerForest {
    struct Node {
        int parent = 0, child[2] = {0, 0};
        int size = 1, vertices = 0;       // items below, and how many of them are loops
        int value = 0;                    // a loop's vertex value; arcs keep 0
        bool loop = false;
        long long sum = 0;
    };
    std::vector<Node> t{Node{0, {0, 0}, 0, 0, 0, false, 0}};
    std::map<std::pair<int, int>, int> arc;
    std::vector<int> spare;               // freed arc nodes, reused

    explicit EulerForest(int n) {         // the loop of vertex v is node v, 1..n
        for (int v = 1; v <= n; ++v) t.push_back(Node{0, {0, 0}, 1, 1, 0, true, 0});
    }
    void pull(int x) {
        Node& n = t[x];
        n.size = 1;
        n.vertices = n.loop;
        n.sum = n.value;
        for (int c : n.child) {
            n.size += t[c].size;
            n.vertices += t[c].vertices;
            n.sum += t[c].sum;
        }
    }
    void rotate(int x) {
        int p = t[x].parent, g = t[p].parent, d = t[p].child[1] == x;
        int moved = t[x].child[1 - d];
        if (g) t[g].child[t[g].child[1] == p] = x;
        t[x].parent = g;
        t[p].child[d] = moved;
        if (moved) t[moved].parent = p;
        t[x].child[1 - d] = p;
        t[p].parent = x;
        pull(p);
        pull(x);
    }
    void splay(int x) {
        while (t[x].parent) {
            int p = t[x].parent, g = t[p].parent;
            if (g) rotate((t[g].child[1] == p) == (t[p].child[1] == x) ? p : x);
            rotate(x);
        }
    }
// [endregion]
// [region sequence]
    int detach(int x, int d) {            // x is a splay root: cut off one side
        int c = t[x].child[d];
        if (c) {
            t[c].parent = 0;
            t[x].child[d] = 0;
            pull(x);
        }
        return c;
    }
    int join(int a, int b) {              // the sequence a followed by the sequence b
        if (!a) return b;
        if (!b) return a;
        while (t[a].child[1]) a = t[a].child[1];
        splay(a);
        t[a].child[1] = b;
        t[b].parent = a;
        pull(a);
        return a;
    }
    int rotate_to_front(int x) {          // the same circular tour, now starting at item x
        splay(x);
        int before = detach(x, 0);
        return join(x, before);
    }
// [endregion]
// [region linkcut]
    bool connected(int u, int v) {
        if (u == v) return true;
        splay(u);
        splay(v);
        return t[u].parent != 0;          // splaying v pushed u down only if they share a tree
    }
    int make_arc(int u, int v) {
        int x;
        if (spare.empty()) {
            x = static_cast<int>(t.size());
            t.push_back(Node{});
        } else {
            x = spare.back();
            spare.pop_back();
            t[x] = Node{};
        }
        arc[{u, v}] = x;
        return x;
    }
    bool link(int u, int v) {
        if (connected(u, v)) return false;
        int a = rotate_to_front(u), b = rotate_to_front(v);
        int go = make_arc(u, v), back = make_arc(v, u);
        join(join(a, go), join(b, back)); // tour of u, step to v, tour of v, step back
        return true;
    }
    bool cut(int u, int v) {
        auto it = arc.find({u, v});
        if (it == arc.end()) return false;
        int go = it->second, back = arc[{v, u}];
        arc.erase({u, v});
        arc.erase({v, u});
        rotate_to_front(go);              // now: go, [tour of v's side], back, [the rest]
        splay(back);
        detach(back, 0);                  // go + v's side
        detach(back, 1);                  // the rest is a finished tree on its own
        splay(go);
        detach(go, 1);                    // v's side is a finished tree on its own
        spare.push_back(go);
        spare.push_back(back);
        return true;
    }
// [endregion]
// [region query]
    void set_value(int v, int value) {
        splay(v);
        t[v].value = value;
        pull(v);
    }
    std::pair<int, long long> component(int v) {   // {number of vertices, sum of values}
        splay(v);
        return {t[v].vertices, t[v].sum};
    }
    // Sum on v's side of the edge (p, v). The caller makes sure the edge exists.
    long long side_sum(int v, int p) {
        cut(p, v);
        long long answer = component(v).second;
        link(p, v);
        return answer;
    }
};
// [endregion]
