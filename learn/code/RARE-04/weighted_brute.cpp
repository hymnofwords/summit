#include <algorithm>
#include <bit>
#include <iostream>
#include "read.hpp"

int main() {
    Network net = read_network();
    int m = (int)net.cables.size();
    std::vector<long long> w(m);
    for (long long& x : w) std::cin >> x;
    auto forest = forest_rule(net.sites, net.cables);
    auto colours = colour_rule(net.colour, net.cap);
    std::vector<long long> best(m + 1, (long long)-4e18);
    std::vector<char> in(m);
    for (unsigned mask = 0; mask < (1U << m); ++mask) {
        long long total = 0;
        for (int i = 0; i < m; ++i) { in[i] = mask >> i & 1U; if (in[i]) total += w[i]; }
        if (forest(in) && colours(in)) best[std::popcount(mask)] = std::max(best[std::popcount(mask)], total);
    }
    for (long long x : best)
        if (x > (long long)-4e18) std::cout << x << ' ';
    std::cout << '\n';
}
