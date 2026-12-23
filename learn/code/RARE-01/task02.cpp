#include <iostream>
#include "certificate.hpp"
#include "read.hpp"

int main() {
    Graph g = read_graph();
    Blossom solver(g);
    solver.solve();
    std::vector<int> missable = missable_vertices(solver), list;
    for (int v = 0; v < solver.n; ++v)
        if (missable[v]) list.push_back(v);
    std::cout << list.size() << '\n';
    for (std::size_t i = 0; i < list.size(); ++i) std::cout << (i ? " " : "") << list[i];
    std::cout << '\n';
}
