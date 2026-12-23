// Triangles, teaching version.
// Input: n and m (3 <= n <= 300, 0 <= m <= n(n-1)/2), then m lines "u v" of an undirected graph with no loops and no repeated pairs.
// Output: the number of triples of nodes that are all joined to each other.
#include <iostream>

// [region solve]
bool joined[300][300];

long long countTriangles(int n) {
    long long total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            if (!joined[i][j]) continue;                      // only look for a third node when i and j are friends
            for (int k = j + 1; k < n; ++k)
                if (joined[i][k] && joined[j][k]) ++total;
        }
    return total;
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        joined[u - 1][v - 1] = joined[v - 1][u - 1] = true;
    }
    std::cout << countTriangles(n) << "\n";
}
