#include <cstdio>
#include <string>
#include "lamps.hpp"
int main() {
    // hub 0 joined to 1,2,3,4; also 1-2. Threshold 2.
    std::vector<std::pair<int, int>> edges{{0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 2}};
    Lamps g(5, edges, 2);
    std::printf("| Vertex | Degree | Kind | Heavy neighbours |\n|---:|---:|---|---|\n");
    for (int v = 0; v < 5; ++v) {
        std::string h;
        for (int w : g.heavy_adj[v]) h += std::to_string(w) + " ";
        std::printf("| %d | %zu | %s | %s|\n", v, g.adj[v].size(), g.heavy(v) ? "heavy" : "light", h.empty() ? "none " : h.c_str());
    }
    std::printf("\n| Operation | Work done | Board of hub 0 | Answer |\n|---|---|---:|---|\n");
    int ops[6][2] = {{1, 1}, {1, 3}, {2, 0}, {2, 2}, {1, 1}, {2, 0}};
    for (auto& op : ops) {
        int v = op[1];
        if (op[0] == 1) {
            g.toggle(v);
            std::string work = g.heavy_adj[v].empty() ? "no board to update" : "update board of hub 0";
            std::printf("| toggle %d (now %s) | %s | %d | - |\n", v, g.lit[v] ? "lit" : "dark", work.c_str(), g.total[0]);
        } else {
            std::string work = g.heavy(v) ? "read the board" : "look at " + std::to_string(g.adj[v].size()) + " neighbours";
            std::printf("| ask %d | %s | %d | %d |\n", v, work.c_str(), g.total[0], g.lit_neighbours(v));
        }
    }
}
