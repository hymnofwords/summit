#include <cstdio>
#include <string>
#include "cycle.hpp"
int main() {
    const char* name = "ABCDEFG";
    std::vector<std::pair<int, int>> edges{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 1}, {4, 2}, {3, 5}, {0, 6}, {1, 3}};
    std::vector<std::vector<int>> g(7);
    for (auto [u, v] : edges) { g[u].push_back(v); g[v].push_back(u); }
    int k = 3;
    auto alive = core(g, k);
    std::printf("| Vertex | Neighbours | Survives peeling with k = 3? |\n|---|---|---|\n");
    for (int v = 0; v < 7; ++v) {
        std::string s;
        for (int to : g[v]) { s += name[to]; s += ' '; }
        std::printf("| %c | %s| %s |\n", name[v], s.c_str(), alive[v] ? "yes" : "no");
    }
    auto c = long_cycle(g, k);
    std::string s;
    for (int v : c) { s += name[v]; s += ' '; }
    std::printf("\nThe function returns the cycle %s(%zu vertices, and it needs at least %d).\n", s.c_str(), c.size(), k + 1);
}
