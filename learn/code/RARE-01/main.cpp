#include <algorithm>
#include "certificate.hpp"
#include "read.hpp"

int main() {
    Graph g = read_graph();
    Blossom solver(g);
    int size = solver.solve();
    int matched = 0;
    for (int v = 0; v < solver.n; ++v) {
        int w = solver.mate[v];
        if (w == -1) continue;
        if (w == v || solver.mate[w] != v || std::find(g[v].begin(), g[v].end(), w) == g[v].end()) return 2;
        ++matched;
    }
    if (matched != 2 * size) return 3;
    std::vector<int> missable = missable_vertices(solver);
    if (tutte_berge_bound(g, barrier(g, missable)) != size) return 4;
    std::cout << size << '\n';
    for (int x : missable) std::cout << x;
    std::cout << '\n';
}
