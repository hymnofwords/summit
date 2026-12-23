#include <cstdio>
#include <string>
#include "lamps.hpp"
// Five lamps, five switches. Prints the upward pass of darken on the tree the search picks.
int main() {
    const int n = 5;
    std::vector<std::pair<int, int>> edges{{0, 1}, {1, 2}, {1, 3}, {3, 4}, {4, 0}};
    std::vector<int> lit{0, 0, 1, 1, 0};
    auto pressed = *darken(n, edges, lit);
    std::printf("Lamps 3 and 4 are lit (string `00110`). Switches: 1-2, 2-3, 2-4, 4-5, 5-1.\n\n");
    std::printf("| Step | Switch pressed | Lit lamps afterwards |\n|---:|---|---|\n");
    int step = 0;
    for (int id : pressed) {
        auto [a, b] = edges[id];
        lit[a] ^= 1, lit[b] ^= 1;
        std::string s;
        for (int i = 0; i < n; ++i)
            if (lit[i]) s += (s.empty() ? "" : ", ") + std::to_string(i + 1);
        std::printf("| %d | %d-%d | %s |\n", ++step, a + 1, b + 1, s.empty() ? "none" : s.c_str());
    }
}
