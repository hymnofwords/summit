#pragma once
#include <random>
#include <string>
#include <utility>
#include <vector>

// A text buffer as an implicit treap of characters.
struct Editor {
    struct Node {
        char ch = 0;
        unsigned pri = 0;
        int size = 0, left = 0, right = 0;
        bool flip = false;
    };
    std::vector<Node> t = std::vector<Node>(1);
    std::mt19937 tickets{20261222};
    int root = 0;

    int make(char c) {
        t.push_back({c, static_cast<unsigned>(tickets()), 1, 0, 0, false});
        return static_cast<int>(t.size()) - 1;
    }
    void pull(int v) { t[v].size = 1 + t[t[v].left].size + t[t[v].right].size; }
    void push(int v) {
        if (v == 0 || !t[v].flip) return;
        std::swap(t[v].left, t[v].right);
        if (t[v].left) t[t[v].left].flip ^= true;
        if (t[v].right) t[t[v].right].flip ^= true;
        t[v].flip = false;
    }
    std::pair<int, int> split(int v, int k) {
        if (v == 0) return {0, 0};
        push(v);
        int before = t[t[v].left].size;
        if (before < k) {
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

    // [region build]
    // Builds a treap of the whole string in O(n), keeping the right spine on a stack.
    int build(const std::string& s) {
        std::vector<int> spine;
        for (char c : s) {
            int v = make(c), below = 0;
            while (!spine.empty() && t[spine.back()].pri > t[v].pri) {
                below = spine.back();
                pull(below);  // nothing will be added under it again
                spine.pop_back();
            }
            t[v].left = below;
            if (!spine.empty()) t[spine.back()].right = v;
            spine.push_back(v);
        }
        int top = 0;
        while (!spine.empty()) {
            top = spine.back();
            pull(top);
            spine.pop_back();
        }
        return top;
    }
    // [endregion]

    // [region commands]
    int size() const { return t[root].size; }
    void insert(int pos, const std::string& s) {  // s starts at index pos
        auto [a, b] = split(root, pos);
        root = merge(merge(a, build(s)), b);
    }
    // Removes len characters from index pos and returns the root of the removed piece.
    int cut(int pos, int len) {
        auto [a, rest] = split(root, pos);
        auto [mid, b] = split(rest, len);
        root = merge(a, b);
        return mid;
    }
    void paste(int pos, int piece) {
        auto [a, b] = split(root, pos);
        root = merge(merge(a, piece), b);
    }
    void reverse(int pos, int len) {
        int piece = cut(pos, len);
        if (piece) t[piece].flip ^= true;
        paste(pos, piece);
    }
    void append(int v, std::string& out) {
        if (v == 0) return;
        push(v);
        append(t[v].left, out);
        out += t[v].ch;
        append(t[v].right, out);
    }
    std::string read(int pos, int len) {
        int piece = cut(pos, len);
        std::string out;
        append(piece, out);
        paste(pos, piece);
        return out;
    }
    std::string text() {
        std::string out;
        append(root, out);
        return out;
    }
    // [endregion]
};
