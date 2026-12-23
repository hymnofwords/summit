// Lift stations: x -> min(hi, max(lo, x + add)), composed over a fixed range.
#include <algorithm>
#include <bit>
#include <cstdint>
#include <iostream>
#include <vector>
using ll = std::int64_t;
struct Lift {
    ll add, lo, hi;
    ll operator()(ll x) const { return std::min(hi, std::max(lo, x + add)); }
};
static Lift then(const Lift& f, const Lift& g) {       // f first
    return {f.add + g.add, g(f.lo), g(f.hi)};
}
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<Lift> a(static_cast<std::size_t>(n));
    for (auto& s : a) std::cin >> s.add >> s.lo >> s.hi;
    std::vector<std::vector<Lift>> level;
    for (int h = 0; (1 << h) < n; ++h) {
        level.push_back(a);
        auto& row = level.back();
        for (int mid = 1 << h; mid < n; mid += 2 << h) {
            for (int i = mid - 2; i >= mid - (1 << h); --i) row[i] = then(a[i], row[i + 1]);
            for (int i = mid + 1; i < n && i < mid + (1 << h); ++i) row[i] = then(row[i - 1], a[i]);
        }
    }
    while (q--) {
        int l, r;
        ll x;
        std::cin >> l >> r >> x;
        --l, --r;
        if (l == r) std::cout << a[std::size_t(l)](x) << '\n';
        else {
            const int h = std::bit_width(unsigned(l ^ r)) - 1;
            std::cout << level[h][r](level[h][l](x)) << '\n';
        }
    }
}
