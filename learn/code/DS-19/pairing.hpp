#pragma once
#include <cstdint>
#include <utility>
#include <vector>

// Each node keeps a list of children. Merging is one comparison.
struct Pairing {
    struct Node { std::int64_t key = 0; int child = 0, next = 0; };   // first child, next sibling
    std::vector<Node> t{Node{}};

    int make(std::int64_t key) {
        t.push_back({key, 0, 0});
        return int(t.size()) - 1;
    }
    // [region merge]
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[b].key < t[a].key) std::swap(a, b);
        t[b].next = t[a].child;                      // the loser becomes the first child
        t[a].child = b;
        return a;
    }
    // [endregion]
    // [region pop]
    int pop(int root) {
        std::vector<int> pairs;
        for (int x = t[root].child; x;) {            // first pass: left to right, two at a time
            const int y = t[x].next;
            const int rest = y ? t[y].next : 0;
            t[x].next = 0;
            if (y) t[y].next = 0;
            pairs.push_back(merge(x, y));
            x = rest;
        }
        int result = 0;
        for (auto it = pairs.rbegin(); it != pairs.rend(); ++it) result = merge(*it, result);   // second pass: right to left
        return result;
    }
    // [endregion]
};
