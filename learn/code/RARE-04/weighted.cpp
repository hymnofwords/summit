#include <iostream>
#include "weighted.hpp"
#include "read.hpp"

// Input: the network, then one weight per cable. Output: best total for 0, 1, 2, ... cables.
int main() {
    Network net = read_network();
    std::vector<long long> w(net.cables.size());
    for (long long& x : w) std::cin >> x;
    auto best = best_by_size(w, forest_rule(net.sites, net.cables), colour_rule(net.colour, net.cap));
    for (long long x : best) std::cout << x << ' ';
    std::cout << '\n';
}
