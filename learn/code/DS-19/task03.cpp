// Ridge walk: reverse segments of height changes, report the highest point of a stretch.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>
#include <utility>
#include <vector>
using ll = std::int64_t;
struct Card { ll total = 0, pre = 0, suf = 0; };   // pre/suf may be empty, so never below 0
static Card join(const Card& a, const Card& b) {
    return {a.total + b.total, std::max(a.pre, a.total + b.pre), std::max(b.suf, b.total + a.suf)};
}
struct Node { int left = 0, right = 0, size = 1; unsigned ticket = 0; bool flipped = false; ll value = 0; Card card; };
static std::vector<Node> t{Node{0, 0, 0, 0, false, 0, {}}};
static void flip(int k) {
    if (!k) return;
    t[k].flipped = !t[k].flipped;
    std::swap(t[k].left, t[k].right);
    std::swap(t[k].card.pre, t[k].card.suf);
}
static void push(int k) {
    if (t[k].flipped) { flip(t[k].left); flip(t[k].right); t[k].flipped = false; }
}
static void pull(int k) {
    const ll v = t[k].value;
    const Card own{v, std::max<ll>(v, 0), std::max<ll>(v, 0)};
    t[k].size = t[t[k].left].size + 1 + t[t[k].right].size;
    t[k].card = join(join(t[t[k].left].card, own), t[t[k].right].card);
}
static void split(int k, int count, int& a, int& b) {
    if (!k) { a = b = 0; return; }
    push(k);
    int rest = 0;
    if (t[t[k].left].size < count) {
        split(t[k].right, count - t[t[k].left].size - 1, rest, b);
        t[k].right = rest;
        a = k;
    } else {
        split(t[k].left, count, a, rest);
        t[k].left = rest;
        b = k;
    }
    pull(k);
}
static int merge(int a, int b) {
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
int main() {
    int n, q, root = 0;
    std::cin >> n >> q;
    std::mt19937 rng(1);
    for (int i = 0; i < n; ++i) {
        Node d;
        std::cin >> d.value;
        d.ticket = unsigned(rng());
        t.push_back(d);
        pull(int(t.size()) - 1);
        root = merge(root, int(t.size()) - 1);
    }
    while (q--) {
        int type, l, r, a, b, c;
        std::cin >> type >> l >> r;
        split(root, l, a, b);
        split(b, r - l + 1, b, c);
        if (type == 1) flip(b);
        else std::cout << t[b].card.pre << '\n';
        root = merge(a, merge(b, c));
    }
}
