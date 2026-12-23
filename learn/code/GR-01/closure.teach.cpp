// Who can reach whom, teaching version.
// Input: n, m and q (1 <= n <= 200, 0 <= m <= n*n, 1 <= q <= 10^5), then m lines "u v" (a one-way road u to v, loops allowed),
// then q lines "a b". For each query print YES if b can be reached from a by following roads (a node reaches itself), else NO.
#include <iostream>

// [region solve]
bool reach[200][200];

void closeUp(int n) {                                          // after this, reach[i][j] says "j is reachable from i"
    for (int i = 0; i < n; ++i) reach[i][i] = true;
    for (int k = 0; k < n; ++k)                               // allow node k as a stopover
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (reach[i][k] && reach[k][j]) reach[i][j] = true;
}
// [endregion]

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        reach[u - 1][v - 1] = true;
    }
    closeUp(n);
    for (int i = 0; i < q; ++i) {
        int a, b;
        std::cin >> a >> b;
        std::cout << (reach[a - 1][b - 1] ? "YES" : "NO") << "\n";
    }
}
