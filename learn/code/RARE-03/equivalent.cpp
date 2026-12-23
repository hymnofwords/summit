#include <iostream>
#include "equivalent.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    auto best = all_pairs(flow_equivalent(in.n, in.edges));
    for (int a = 0; a < in.n; ++a)
        for (int b = a + 1; b < in.n; ++b) std::cout << best[a][b] << ' ';
    std::cout << '\n';
}
