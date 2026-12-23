#include <algorithm>
#include <iostream>
#include <vector>
// Versions under range add and range MAXIMUM, with tags that stay put.
struct Node { long long best = 0, add = 0; int left = 0, right = 0; };
std::vector<Node> t(1);
std::vector<long long> a;
int build(int lo, int hi) {
    int k = static_cast<int>(t.size());
    t.push_back({});
    if (lo == hi) { t[k].best = a[lo]; return k; }
    int mid = (lo + hi) / 2;
    int l = build(lo, mid), r = build(mid + 1, hi);
    t[k] = {std::max(t[l].best, t[r].best), 0, l, r};
    return k;
}
int update(int old, int lo, int hi, int l, int r, long long x) {
    if (r < lo || hi < l) return old;
    int k = static_cast<int>(t.size());
    t.push_back(Node(t[old]));
    if (l <= lo && hi <= r) {
        t[k].best += x;
        t[k].add += x;
        return k;
    }
    int mid = (lo + hi) / 2;
    int p = update(t[k].left, lo, mid, l, r, x), s = update(t[k].right, mid + 1, hi, l, r, x);
    t[k].left = p;
    t[k].right = s;
    t[k].best = std::max(t[p].best, t[s].best) + t[k].add;
    return k;
}
long long query(int k, int lo, int hi, int l, int r, long long above) {
    if (r < lo || hi < l) return -(1LL << 62);
    if (l <= lo && hi <= r) return t[k].best + above;
    int mid = (lo + hi) / 2;
    above += t[k].add;
    return std::max(query(t[k].left, lo, mid, l, r, above), query(t[k].right, mid + 1, hi, l, r, above));
}
int main() {
    int n, q;
    std::cin >> n >> q;
    a.resize(n);
    for (auto& x : a) std::cin >> x;
    std::vector<int> root{build(0, n - 1)};
    while (q--) {
        int op, v, l, r;
        std::cin >> op >> v >> l >> r;
        --l, --r;
        if (op == 1) {
            long long x;
            std::cin >> x;
            root.push_back(update(root[v], 0, n - 1, l, r, x));
        } else std::cout << query(root[v], 0, n - 1, l, r, 0) << '\n';
    }
}
