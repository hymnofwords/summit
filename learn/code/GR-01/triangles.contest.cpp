// Triangles, contest version: each row of the matrix is a bitset, so one AND handles 64 candidate nodes at once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    // [region snippet]
    vector<bitset<3000>> row(n);
    vector<pair<int, int>> edges(m);
    for (auto& [u, v] : edges) {
        scanf("%d %d", &u, &v);
        --u; --v;
        row[u][v] = row[v][u] = 1;
    }
    long long total = 0;
    for (auto [u, v] : edges) total += (row[u] & row[v]).count();     // common neighbours of an edge close triangles
    total /= 3;                                                        // each triangle is seen from its three edges
    // [endregion]
    printf("%lld\n", total);
}
