#pragma once
#include <cstdint>
#include <utility>
#include <vector>

// Min-heaps that can be merged and shifted. Node 0 means "empty".
struct Leftist {
    struct Node {
        std::int64_t key = 0, add = 0;               // add: still owed to the children
        int left = 0, right = 0, npl = 0;            // npl: nodes on the shortest way down
    };
    std::vector<Node> t{Node{}};

    int make(std::int64_t key) {
        t.push_back({key, 0, 0, 0, 1});
        return int(t.size()) - 1;
    }
    void shift(int k, std::int64_t d) {
        if (k) t[k].key += d, t[k].add += d;
    }
    void push(int k) {
        shift(t[k].left, t[k].add);
        shift(t[k].right, t[k].add);
        t[k].add = 0;
    }
    // [region merge]
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[b].key < t[a].key) std::swap(a, b);    // the smaller root wins
        push(a);
        t[a].right = merge(t[a].right, b);           // walk down the right side only
        if (t[t[a].left].npl < t[t[a].right].npl) std::swap(t[a].left, t[a].right);
        t[a].npl = t[t[a].right].npl + 1;
        return a;
    }
    // [endregion]
    int pop(int root) {                              // returns the new root
        push(root);
        return merge(t[root].left, t[root].right);
    }
};
