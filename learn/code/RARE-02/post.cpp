#include "dom.hpp"
#include "io.hpp"

// [region post]
// Input gives the graph and the EXIT t. For every vertex: the first other vertex that every
// route from it to t must pass. Reverse the edges, then dominate from t.
int main() {
    Input g = read_graph();
    std::vector<std::vector<int>> back(g.n);
    for (int u = 0; u < g.n; ++u)
        for (int v : g.out[u]) back[v].push_back(u);
    print_idom(dominators(back, g.s));
}
// [endregion]
