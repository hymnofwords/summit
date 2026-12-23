#include <iostream>
#include "read.hpp"

int main() {
    Graph g = read_graph();
    for (const auto& list : g)
        if (list.empty()) {
            std::cout << -1 << '\n';
            return 0;
        }
    Blossom solver(g);
    std::cout << (int)g.size() - solver.solve() << '\n';
}
