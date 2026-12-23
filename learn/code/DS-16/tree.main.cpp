#include "tree.hpp"
#include "treeio.hpp"
int main() {
    TreeInput in = read_tree();
    for (auto [d, l] : path_colours(in.n, in.adj, in.colour, in.asks)) std::cout << d << ' ' << l << '\n';
}
