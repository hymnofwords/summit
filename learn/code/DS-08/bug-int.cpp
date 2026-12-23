// Buggy on purpose (DS-08.01, watch "Totals in int"): the node totals are int.
// Input: n, n values, then l r. Prints sum(l, r). With three values of 10^9 the root's
// total, 3*10^9, does not fit in int (limit 2147483647).
#include <iostream>
#include <vector>

std::vector<int> node;
void build(const std::vector<int>& a, int k, int lo, int hi) {
    if (lo == hi) { node[k] = a[lo]; return; }
    int mid = lo + (hi - lo) / 2;
    build(a, 2 * k, lo, mid);
    build(a, 2 * k + 1, mid + 1, hi);
    node[k] = node[2 * k] + node[2 * k + 1];   // BUG: int + int can overflow
}
int query(int k, int lo, int hi, int l, int r) {
    if (r < lo || hi < l) return 0;
    if (l <= lo && hi <= r) return node[k];
    int mid = lo + (hi - lo) / 2;
    return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
}
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (auto& v : a) std::cin >> v;
    node.assign(4 * n, 0);
    build(a, 1, 0, n - 1);
    int l, r;
    std::cin >> l >> r;
    std::cout << query(1, 0, n - 1, l, r) << '\n';
    return 0;
}
