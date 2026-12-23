#include <iostream>
#include "intersect.hpp"
#include "oracles.hpp"

// Sites m k, then m lines "u v contractor", then k limits.
int main() {
    int sites, m, k;
    std::cin >> sites >> m >> k;
    std::vector<Cable> cables(m);
    std::vector<int> colour(m), cap(k);
    for (int i = 0; i < m; ++i) {
        std::cin >> cables[i].u >> cables[i].v >> cables[i].colour;
        colour[i] = cables[i].colour;
    }
    for (int& c : cap) std::cin >> c;
    std::vector<char> in = intersect(m, forest_rule(sites, cables), colour_rule(colour, cap));
    int size = 0;
    for (char c : in) size += c;
    std::cout << size << '\n';
}
