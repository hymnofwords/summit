// Buggy on purpose (DS-08.02, watch "An empty card made of LLONG_MIN"): the best-run tree is
// queried in the DS-08.01 style, where an outside node returns an "empty" card whose prefix,
// suffix and best are LLONG_MIN. Merging it adds LLONG_MIN to a negative number: overflow.
// Input: n, n values, then l r. Prints best(l, r).
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

struct Stretch { long long total, prefix, suffix, best; };
const Stretch EMPTY = {0, LLONG_MIN, LLONG_MIN, LLONG_MIN};   // BUG: "minus infinity" that is not safe to add to
Stretch merge(const Stretch& l, const Stretch& r) {
    return {l.total + r.total, std::max(l.prefix, l.total + r.prefix), std::max(r.suffix, r.total + l.suffix),
            std::max({l.best, r.best, l.suffix + r.prefix})};
}
std::vector<Stretch> node;
void build(const std::vector<long long>& a, int k, int lo, int hi) {
    if (lo == hi) { node[k] = {a[lo], a[lo], a[lo], a[lo]}; return; }
    int mid = lo + (hi - lo) / 2;
    build(a, 2 * k, lo, mid);
    build(a, 2 * k + 1, mid + 1, hi);
    node[k] = merge(node[2 * k], node[2 * k + 1]);
}
Stretch query(int k, int lo, int hi, int l, int r) {
    if (r < lo || hi < l) return EMPTY;
    if (l <= lo && hi <= r) return node[k];
    int mid = lo + (hi - lo) / 2;
    return merge(query(2 * k, lo, mid, l, r), query(2 * k + 1, mid + 1, hi, l, r));
}
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    node.assign(4 * n, Stretch{});
    build(a, 1, 0, n - 1);
    int l, r;
    std::cin >> l >> r;
    std::cout << query(1, 0, n - 1, l, r).best << '\n';
    return 0;
}
