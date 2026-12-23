#pragma once
#include <random>
#include <utility>
#include <vector>
#include "fn.hpp"

// Booths in a row that can be reversed and moved. An implicit treap, 0-based.
struct Seq {
    // [region node]
    struct Node {
        int left = 0, right = 0, size = 1;
        unsigned ticket = 0;
        bool flipped = false;                        // children still to be swapped
        Fn self, fwd, bwd;                           // own booth, left-to-right, right-to-left
    };
    // [endregion]
    std::vector<Node> t{Node{}};
    std::mt19937 rng{12345};
    int root = 0;

    Seq() { t[0].size = 0; }

    // [region flip]
    void flip(int k) {
        if (!k) return;
        t[k].flipped = !t[k].flipped;
        std::swap(t[k].fwd, t[k].bwd);               // the summary is right at once
        std::swap(t[k].left, t[k].right);
    }
    void push(int k) {
        if (!t[k].flipped) return;
        flip(t[k].left);
        flip(t[k].right);
        t[k].flipped = false;
    }
    // [endregion]
    // [region pull]
    void pull(int k) {
        const Node& L = t[t[k].left];
        const Node& R = t[t[k].right];
        t[k].size = L.size + 1 + R.size;
        t[k].fwd = then(then(L.fwd, t[k].self), R.fwd);
        t[k].bwd = then(then(R.bwd, t[k].self), L.bwd);
    }
    // [endregion]

    void split(int k, int count, int& a, int& b) {   // a gets the first `count` booths
        if (!k) { a = b = 0; return; }
        push(k);
        if (t[t[k].left].size < count) {
            int rest = 0;
            split(t[k].right, count - t[t[k].left].size - 1, rest, b);
            t[k].right = rest;
            a = k;
        } else {
            int rest = 0;
            split(t[k].left, count, a, rest);
            t[k].left = rest;
            b = k;
        }
        pull(k);
    }
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (t[a].ticket > t[b].ticket) {
            push(a);
            const int m = merge(t[a].right, b);
            t[a].right = m;
            pull(a);
            return a;
        }
        push(b);
        const int m = merge(a, t[b].left);
        t[b].left = m;
        pull(b);
        return b;
    }

    void append(const Fn& f) {
        Node d;
        d.ticket = unsigned(rng());
        d.self = d.fwd = d.bwd = f;
        t.push_back(d);
        root = merge(root, int(t.size()) - 1);
    }

    // [region ops]
    void reverse(int l, int r) {
        int a, b, c;
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
        flip(b);
        root = merge(a, merge(b, c));
    }
    void move(int l, int r, int p) {                 // cut l..r, reinsert at position p of the rest
        int a, b, c, rest, x, y;
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
        rest = merge(a, c);
        split(rest, p, x, y);
        root = merge(x, merge(b, y));
    }
    void set(int i, const Fn& f) {
        int a, b, c;
        split(root, i, a, b);
        split(b, 1, b, c);
        t[b].self = f;
        pull(b);
        root = merge(a, merge(b, c));
    }
    Fn get(int l, int r) {
        int a, b, c;
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
        const Fn result = t[b].fwd;
        root = merge(a, merge(b, c));
        return result;
    }
    // [endregion]
};
