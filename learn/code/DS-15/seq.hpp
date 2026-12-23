#pragma once
#include <random>
#include <utility>
#include <vector>

// [region node]
// An implicit treap: a sequence. The position of a node is never stored.
struct Sequence {
    struct Node {
        long long val = 0, sum = 0;
        unsigned pri = 0;
        int size = 0, left = 0, right = 0;
        bool flip = false;  // "my two sides still need swapping"
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{20261222};
    int root = 0;

    int make(long long x) {
        t.push_back({x, x, static_cast<unsigned>(tickets()), 1, 0, 0, false});
        return static_cast<int>(t.size()) - 1;
    }
    void pull(int v) {
        const Node& a = t[t[v].left];
        const Node& b = t[t[v].right];
        t[v].size = 1 + a.size + b.size;
        t[v].sum = t[v].val + a.sum + b.sum;
    }
    // [endregion]

    // [region push]
    void push(int v) {
        if (v == 0 || !t[v].flip) return;
        std::swap(t[v].left, t[v].right);
        if (t[v].left) t[t[v].left].flip = !t[t[v].left].flip;
        if (t[v].right) t[t[v].right].flip = !t[t[v].right].flip;
        t[v].flip = false;
    }
    // [endregion]

    // [region split-merge]
    // Cuts subtree v into {its first k items, the rest}.
    std::pair<int, int> split(int v, int k) {
        if (v == 0) return {0, 0};
        push(v);  // the sides must be in their true order before counting
        int before = t[t[v].left].size;
        if (before < k) {  // v belongs to the first part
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

    // Glues sequence a in front of sequence b.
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
    // [endregion]

    // [region ops]
    int size() const { return t[root].size; }
    void insert(int pos, long long x) {  // x becomes item pos
        auto [a, b] = split(root, pos);
        root = merge(merge(a, make(x)), b);
    }
    void erase(int pos) {
        auto [a, rest] = split(root, pos);
        auto [gone, b] = split(rest, 1);
        (void)gone;
        root = merge(a, b);
    }
    // Runs f on the piece holding items l..r (inclusive), then glues it back.
    template <class F>
    void with_range(int l, int r, F f) {
        auto [a, rest] = split(root, l);
        auto [mid, b] = split(rest, r - l + 1);
        f(mid);
        root = merge(merge(a, mid), b);
    }
    void reverse(int l, int r) {
        with_range(l, r, [&](int mid) { if (mid) t[mid].flip = !t[mid].flip; });
    }
    long long sum(int l, int r) {
        long long answer = 0;
        with_range(l, r, [&](int mid) { answer = t[mid].sum; });
        return answer;
    }
    // Cuts items l..r out and puts them back so that the block starts at index pos
    // of the sequence without the block.
    void move(int l, int r, int pos) {
        auto [a, rest] = split(root, l);
        auto [mid, b] = split(rest, r - l + 1);
        auto [c, d] = split(merge(a, b), pos);
        root = merge(merge(c, mid), d);
    }
    // [endregion]

    void collect(int v, std::vector<long long>& out) {
        if (v == 0) return;
        push(v);
        collect(t[v].left, out);
        out.push_back(t[v].val);
        collect(t[v].right, out);
    }
};
