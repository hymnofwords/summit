#include <cstdio>
#include "mst.hpp"
int main() {
    int e[][3] = {{1, 2, 7}, {2, 3, 4}, {3, 4, 9}, {1, 3, 8}, {1, 4, 5}, {2, 4, 2}};
    GrowingForest g(4, 6);
    std::printf("| Road | Heaviest on the old route | Decision | Total | Groups |\n|---|---|---|---:|---:|\n");
    for (auto& [u, v, w] : e) {
        int worst = 0;
        bool had = g.bottleneck(u, v, worst);
        g.add(u, v, w);
        char old[16] = "no route";
        if (had) std::snprintf(old, sizeof old, "%d", worst);
        const char* what = !had ? "take it" : w < worst ? "swap it in" : "ignore it";
        std::printf("| %d-%d, cost %d | %s | %s | %lld | %d |\n", u, v, w, old, what, g.total, g.groups);
    }
}
