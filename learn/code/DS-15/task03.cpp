#include <algorithm>
#include <climits>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
struct Node {
    int val = 0, low = INT_MAX, size = 0, left = 0, right = 0;
    unsigned pri = 0;
    bool flip = false;
};
std::vector<Node> t(1);
void pull(int v) {
    t[v].size = 1 + t[t[v].left].size + t[t[v].right].size;
    t[v].low = std::min({t[v].val, t[t[v].left].low, t[t[v].right].low});
}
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
// Position, inside subtree v, of the leftmost item with the smallest value.
int leftmost_min(int v) {
    int skipped = 0, want = t[v].low;
    while (true) {
        push(v);
        int l = t[v].left;
        if (l != 0 && t[l].low == want) v = l;
        else if (t[v].val == want) return skipped + t[l].size;
        else {
            skipped += t[l].size + 1;
            v = t[v].right;
        }
    }
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::mt19937 tickets(5);
    int n, q, root = 0;
    std::cin >> n >> q;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        t.push_back({x, x, 1, 0, 0, static_cast<unsigned>(tickets()), false});
        root = merge(root, static_cast<int>(t.size()) - 1);
    }
    while (q--) {
        int c, l, r;
        std::cin >> c >> l >> r;
        auto [a, rest] = split(root, l);
        auto [m, b] = split(rest, r - l + 1);
        if (c == 1) t[m].flip ^= true;
        else std::cout << t[m].low << ' ' << l + leftmost_min(m) << '\n';
        root = merge(merge(a, m), b);
    }
}
