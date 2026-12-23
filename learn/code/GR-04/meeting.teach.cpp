// Meeting town, teaching version: Floyd-Warshall, then the town whose farthest neighbour is nearest.
// Input: n m, then m two-way roads u v w. Output: "c r" where town c has the smallest farthest distance r to any other town
// (the smallest such c on ties), or NO if some pair of towns is not connected.
#include <iostream>
#include <vector>
// [region solve]
// d[i][j] becomes the cheapest distance between i and j. Round k allows town k as a stop in the middle.
void floydWarshall(std::vector<std::vector<long long>>& d, long long inf) {
    int n = d.size() - 1;
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i) {
            if (d[i][k] == inf) continue;                          // never add to "infinity"
            for (int j = 1; j <= n; ++j)
                if (d[k][j] != inf && d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        }
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    const long long INF = 4e18;
    std::vector<std::vector<long long>> d(n + 1, std::vector<long long>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        d[u][v] = std::min(d[u][v], w);
        d[v][u] = std::min(d[v][u], w);
    }
    floydWarshall(d, INF);
    long long bestRadius = INF;
    int bestTown = 0;
    for (int c = 1; c <= n; ++c) {
        long long radius = 0;
        for (int v = 1; v <= n; ++v) radius = std::max(radius, d[c][v]);
        if (radius == INF) {
            std::cout << "NO\n";
            return 0;
        }
        if (radius < bestRadius) {
            bestRadius = radius;
            bestTown = c;
        }
    }
    std::cout << bestTown << " " << bestRadius << "\n";
}
