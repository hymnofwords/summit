#include <iostream>
#include "check.hpp"
#include "read.hpp"

int main() {
    Input in = read_network();
    CutTree tree = gomory_hu(in.n, in.edges);
    if (!is_cut_tree(tree, in.edges)) return 2;
    auto best = all_pairs(tree);
    for (int a = 0; a < in.n; ++a)
        for (int b = a + 1; b < in.n; ++b) std::cout << best[a][b] << ' ';
    std::cout << '\n';
}
