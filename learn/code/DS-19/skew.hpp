#pragma once
#include <cstdint>
#include <utility>
#include <vector>

// The same job with no npl field: swap the children on every step of the merge.
struct Skew {
    struct Node { std::int64_t key = 0, add = 0; int left = 0, right = 0; };
    std::vector<Node> t{Node{}};

    int make(std::int64_t key) {
        t.push_back({key, 0, 0, 0});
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
    int merge(int a, int b) {                        // a loop: one merge can be long
        if (!a || !b) return a ? a : b;
        if (t[b].key < t[a].key) std::swap(a, b);
        const int root = a;
        while (true) {
            push(a);
            int next = t[a].right;
            t[a].right = t[a].left;                  // the swap
            if (!next) { t[a].left = b; break; }
            if (!b) { t[a].left = next; break; }
            if (t[b].key < t[next].key) std::swap(next, b);
            t[a].left = next;
            a = next;
        }
        return root;
    }
    // [endregion]
    int pop(int root) {
        push(root);
        return merge(t[root].left, t[root].right);
    }
};
