// Shortest round trip, contest version: for n up to about 15 the subset table gives the answer without any search.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<int>> d(n, vector<int>(n));
    for (auto& row : d) for (int& x : row) scanf("%d", &x);
    // [region snippet]
    const int INF = 1e9;
    // cost[mask][v] = cheapest way to start at city 0, visit exactly the cities of mask (0 included) and stand at v.
    vector<vector<int>> cost(1 << n, vector<int>(n, INF));
    cost[1][0] = 0;
    for (int mask = 1; mask < (1 << n); mask += 2)               // masks that contain city 0
        for (int v = 0; v < n; ++v) {
            if (cost[mask][v] == INF) continue;
            for (int u = 0; u < n; ++u)
                if (!(mask >> u & 1)) cost[mask | 1 << u][u] = min(cost[mask | 1 << u][u], cost[mask][v] + d[v][u]);
        }
    int answer = INF;
    for (int v = 1; v < n; ++v) answer = min(answer, cost[(1 << n) - 1][v] + d[v][0]);
    // [endregion]
    printf("%d\n", answer);
}
