#include <algorithm>
#include <bit>
#include <iostream>
#include "read.hpp"

int main() {
    Network net = read_network();
    int m = (int)net.cables.size();
    auto forest = forest_rule(net.sites, net.cables);
    auto colours = colour_rule(net.colour, net.cap);
    int best = 0;
    std::vector<char> in(m);
    for (unsigned mask = 0; mask < (1U << m); ++mask) {
        for (int i = 0; i < m; ++i) in[i] = mask >> i & 1U;
        if (forest(in) && colours(in)) best = std::max(best, std::popcount(mask));
    }
    std::cout << best << " proved\n";
}
