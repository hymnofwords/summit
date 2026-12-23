#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
#include "gomory_hu.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree tree = gomory_hu(in.n, in.edges);
    auto best = all_pairs(tree);
    int q;
    std::cin >> q;
    for (int a, b; q--;) {
        std::cin >> a >> b;
        std::cout << best[a][b] << '\n';
    }
}
