#include <bit>
#include <iostream>
#include "read.hpp"

int main() {
    Network net = read_network();
    int m = (int)net.cables.size();
    auto forest = forest_rule(net.sites, net.cables);
    auto colours = colour_rule(net.colour, net.cap);
    std::vector<char> in(m);
    for (unsigned mask = 0; mask < (1U << m); ++mask) {
        if (std::popcount(mask) != net.sites - 1) continue;
        for (int i = 0; i < m; ++i) in[i] = mask >> i & 1U;
        if (forest(in) && colours(in)) { std::cout << "yes\n"; return 0; }
    }
    std::cout << "no\n";
}
