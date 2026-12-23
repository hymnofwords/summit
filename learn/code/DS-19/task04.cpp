// Gift vouchers: vouchers arrive and expire; can an exact total be paid?
#include <bitset>
#include <iostream>
#include <vector>
using Row = std::bitset<5001>;
static std::vector<std::vector<int>> node;
static std::vector<int> want;
static void add(int k, int lo, int hi, int l, int r, int v) {
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { node[k].push_back(v); return; }
    const int mid = (lo + hi) / 2;
    add(2 * k, lo, mid, l, r, v);
    add(2 * k + 1, mid + 1, hi, l, r, v);
}
static void walk(int k, int lo, int hi, Row reach) {
    for (int v : node[k]) reach |= reach << v;
    if (lo == hi) { std::cout << (reach[std::size_t(want[std::size_t(lo)])] ? "YES" : "NO") << '\n'; return; }
    const int mid = (lo + hi) / 2;
    walk(2 * k, lo, mid, reach);
    walk(2 * k + 1, mid + 1, hi, reach);
}
int main() {
    int q;
    std::cin >> q;
    std::vector<int> value, born, died;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        if (type == 1) {
            value.push_back(x);
            born.push_back(int(want.size()));
            died.push_back(-1);
        } else if (type == 2) {
            if (died[std::size_t(x - 1)] < 0) died[std::size_t(x - 1)] = int(want.size());
        } else want.push_back(x);
    }
    const int m = int(want.size());
    if (!m) return 0;
    node.assign(std::size_t(4 * m + 4), {});
    for (std::size_t i = 0; i < value.size(); ++i) {
        const int to = (died[i] < 0 ? m : died[i]) - 1;
        if (born[i] <= to) add(1, 0, m - 1, born[i], to, value[i]);
    }
    Row start;
    start[0] = true;
    walk(1, 0, m - 1, start);
}
