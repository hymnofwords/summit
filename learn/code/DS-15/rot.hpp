#pragma once
#include <random>
#include <vector>

// [region rotate]
// The other way to insert: add a leaf, then rotate it up while its ticket is smaller.
struct RotTreap {
    struct Node {
        int key = 0;
        unsigned pri = 0;
        int size = 0;
        int left = 0, right = 0;
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{777};
    int root = 0;

    void pull(int v) { t[v].size = 1 + t[t[v].left].size + t[t[v].right].size; }
    int rotate_right(int v) {  // the left child comes up
        int c = t[v].left;
        t[v].left = t[c].right;
        t[c].right = v;
        pull(v);
        pull(c);
        return c;
    }
    int rotate_left(int v) {  // the right child comes up
        int c = t[v].right;
        t[v].right = t[c].left;
        t[c].left = v;
        pull(v);
        pull(c);
        return c;
    }
    int insert_at(int v, int x) {
        if (v == 0) {
            t.push_back({x, static_cast<unsigned>(tickets()), 1, 0, 0});
            return static_cast<int>(t.size()) - 1;
        }
        if (x < t[v].key) {
            int c = insert_at(t[v].left, x);
            t[v].left = c;
            if (t[c].pri < t[v].pri) return rotate_right(v);
        } else if (t[v].key < x) {
            int c = insert_at(t[v].right, x);
            t[v].right = c;
            if (t[c].pri < t[v].pri) return rotate_left(v);
        }
        pull(v);
        return v;
    }
    void insert(int x) { root = insert_at(root, x); }
    // [endregion]

    // Rotate the doomed node down until it has a free side.
    int erase_at(int v, int x) {
        if (v == 0) return 0;
        if (x < t[v].key) t[v].left = erase_at(t[v].left, x);
        else if (t[v].key < x) t[v].right = erase_at(t[v].right, x);
        else {
            if (t[v].left == 0) return t[v].right;
            if (t[v].right == 0) return t[v].left;
            if (t[t[v].left].pri < t[t[v].right].pri) {
                v = rotate_right(v);
                t[v].right = erase_at(t[v].right, x);
            } else {
                v = rotate_left(v);
                t[v].left = erase_at(t[v].left, x);
            }
        }
        pull(v);
        return v;
    }
    void erase(int x) { root = erase_at(root, x); }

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
    int size() const { return t[root].size; }
};
