#pragma once
#include <random>
#include <utility>
#include <vector>

// [region node]
// An ordered set of distinct ints: a search tree by key and a heap by priority.
// Node 0 is "no node". It has size 0, so size look-ups never need a test.
struct Treap {
    struct Node {
        int key = 0;
        unsigned pri = 0;  // the lottery ticket: the smallest one sits highest
        int size = 0;      // nodes in this subtree
        int left = 0, right = 0;
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{20261222};
    int root = 0;

    int make(int key) {
        t.push_back({key, static_cast<unsigned>(tickets()), 1, 0, 0});
        return static_cast<int>(t.size()) - 1;
    }
    void pull(int v) { t[v].size = 1 + t[t[v].left].size + t[t[v].right].size; }
    // [endregion]

    // [region split-merge]
    // Cuts subtree v into {keys < x, keys >= x}.
    std::pair<int, int> split(int v, int x) {
        if (v == 0) return {0, 0};
        if (t[v].key < x) {  // v and its left subtree are all small
            auto [small, big] = split(t[v].right, x);
            t[v].right = small;
            pull(v);
            return {v, big};
        }
        auto [small, big] = split(t[v].left, x);  // v and its right are all big
        t[v].left = big;
        pull(v);
        return {small, v};
    }

    // Joins two treaps; every key in a is smaller than every key in b.
    int merge(int a, int b) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (t[a].pri < t[b].pri) {  // a's ticket wins, so a stays on top
            t[a].right = merge(t[a].right, b);
            pull(a);
            return a;
        }
        t[b].left = merge(a, t[b].left);
        pull(b);
        return b;
    }
    // [endregion]

    // [region update]
    bool contains(int x) const {
        int v = root;
        while (v != 0 && t[v].key != x) v = x < t[v].key ? t[v].left : t[v].right;
        return v != 0;
    }

    bool insert(int x) {
        if (contains(x)) return false;
        auto [small, big] = split(root, x);
        root = merge(merge(small, make(x)), big);
        return true;
    }

    // Walks down to x and replaces that node by the merge of its two children.
    int erase_at(int v, int x) {
        if (t[v].key == x) return merge(t[v].left, t[v].right);
        if (x < t[v].key) t[v].left = erase_at(t[v].left, x);
        else t[v].right = erase_at(t[v].right, x);
        pull(v);
        return v;
    }

    bool erase(int x) {
        if (!contains(x)) return false;
        root = erase_at(root, x);
        return true;
    }
    // [endregion]

    // [region order]
    int size() const { return t[root].size; }

    // The k-th smallest key, counting from 0. Needs 0 <= k < size().
    int kth(int k) const {
        int v = root;
        while (true) {
            int before = t[t[v].left].size;
            if (k < before) v = t[v].left;
            else if (k == before) return t[v].key;
            else {
                k -= before + 1;
                v = t[v].right;
            }
        }
    }

    // How many keys are smaller than x. x need not be present.
    int rank(int x) const {
        int v = root, count = 0;
        while (v != 0) {
            if (t[v].key < x) {
                count += t[t[v].left].size + 1;
                v = t[v].right;
            } else {
                v = t[v].left;
            }
        }
        return count;
    }
    // [endregion]

    int height(int v) const {
        if (v == 0) return 0;
        int a = height(t[v].left), b = height(t[v].right);
        return 1 + (a > b ? a : b);
    }
};
