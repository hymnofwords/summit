#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<pair<int, int>> e(m);
    for (auto& p : e) scanf("%d %d", &p.first, &p.second);
    const int INF = 1e9;
    vector<int> d(n + 1, INF); d[1] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (auto [a, b] : e) {
            if (d[a] + 1 < d[b]) { d[b] = d[a] + 1; ch = true; }
            if (d[b] + 1 < d[a]) { d[a] = d[b] + 1; ch = true; }
        }
    }
    for (int v = 1; v <= n; ++v) printf("%d%c", d[v] >= INF ? -1 : d[v], v < n ? ' ' : '\n');
}
