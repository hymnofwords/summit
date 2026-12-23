#include <cmath>
#include "graphio.hpp"
#include "lamps.hpp"
#include "triangles.hpp"
int main() {
    Graph g = read_graph();
    int limit = static_cast<int>(std::sqrt(2.0 * g.edges.size()));
    Lamps lamps(g.n, g.edges, limit);
    for (int i = 0; i < g.q; ++i) {
        int kind, v;
        std::cin >> kind >> v;
        if (kind == 1) lamps.toggle(v - 1);
        else std::cout << lamps.lit_neighbours(v - 1) << '\n';
    }
    std::cout << count_triangles(g.n, g.edges) << '\n';
}
