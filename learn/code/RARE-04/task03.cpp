#include <algorithm>
#include <iostream>
#include "intersect.hpp"
#include "oracles.hpp"

// Sites m, then m lines "u v contractor".
int main() {
    int sites, m;
    std::cin >> sites >> m;
    std::vector<Cable> cables(m);
    std::vector<int> colour(m);
    int k = 0;
    for (int i = 0; i < m; ++i) {
        std::cin >> cables[i].u >> cables[i].v >> cables[i].colour;
        colour[i] = cables[i].colour;
        k = std::max(k, colour[i] + 1);
    }
    std::vector<int> cap(k, 1);
    // How many joins do the cables outside `gone` achieve?
    auto joins = [&](const std::vector<char>& gone) {
        Dsu d(sites);
        int count = 0;
        for (int i = 0; i < m; ++i)
            if (!gone[i]) count += d.join(cables[i].u, cables[i].v);
        return count;
    };
    int full = joins(std::vector<char>(m, 0));
    auto spare = [&](const std::vector<char>& gone) { return joins(gone) == full; };
    std::vector<char> in = intersect(m, spare, colour_rule(colour, cap));
    int size = 0;
    for (char c : in) size += c;
    std::cout << size << '\n';
}
