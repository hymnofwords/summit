#include <bits/stdc++.h>
using namespace std;
int main() {
    int w[4][4] = {{0,2,9,10},{1,0,6,4},{15,7,0,8},{6,3,12,0}};
    static int best[16][4];
    for (auto& r : best) for (int& x : r) x = 1000;
    best[1][0] = 0;
    for (int s = 1; s < 16; ++s) for (int v = 0; v < 4; ++v) if (best[s][v] < 1000) for (int u = 0; u < 4; ++u) if (!(s >> u & 1)) best[s|1<<u][u] = min(best[s|1<<u][u], best[s][v] + w[v][u]);
    printf("Cheapest paths from city 0, by set of visited cities and last city.\n\n| visited | ends at 1 | ends at 2 | ends at 3 |\n|:---:|:---:|:---:|:---:|\n");
    for (int s : {3, 5, 9, 7, 11, 13, 15}) {
        printf("| {0");
        for (int v = 1; v < 4; ++v) if (s >> v & 1) printf(",%d", v);
        printf("} |");
        for (int v = 1; v < 4; ++v) if (s >> v & 1) printf(" %d |", best[s][v]); else printf(" - |");
        printf("\n");
    }
    int ans = 1000;
    for (int v = 1; v < 4; ++v) ans = min(ans, best[15][v] + w[v][0]);
    printf("\nClosing the loop, the cheapest tour costs %d.\n", ans);
}
