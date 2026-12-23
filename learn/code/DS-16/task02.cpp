#include <cmath>
#include <iostream>
#include "tree.hpp"
#include "treeio.hpp"
// For each path, count colours that appear an even number of times (at least twice).
int main() {
    TreeInput in = read_tree();
    Tour tour(in.n, in.adj);
    int block = std::max(1, static_cast<int>(2 * in.n / std::sqrt(in.q + 1.0)));
    std::vector<PathRange> range;
    for (auto [u, v] : in.asks) range.push_back(path_range(tour, u, v));
    std::vector<int> ids(in.q);
    for (int i = 0; i < in.q; ++i) ids[i] = i;
    std::sort(ids.begin(), ids.end(), [&](int x, int y) {
        int bx = range[x].l / block, by = range[y].l / block;
        return bx != by ? bx < by : range[x].r < range[y].r;
    });
    std::vector<int> count(in.n, 0), answer(in.q);
    std::vector<char> inside(in.n, 0);
    int even = 0;
    auto toggle = [&](int v) {
        int& c = count[in.colour[v]];
        even -= c > 0 && c % 2 == 0;
        c += inside[v] ? -1 : 1;
        inside[v] = !inside[v];
        even += c > 0 && c % 2 == 0;
    };
    int l = 0, r = -1;
    for (int i : ids) {
        auto [ql, qr, extra] = range[i];
        while (l > ql) toggle(tour.order[--l]);
        while (r < qr) toggle(tour.order[++r]);
        while (l < ql) toggle(tour.order[l++]);
        while (r > qr) toggle(tour.order[r--]);
        if (extra >= 0) toggle(extra);
        answer[i] = even;
        if (extra >= 0) toggle(extra);
    }
    for (int x : answer) std::cout << x << '\n';
}
