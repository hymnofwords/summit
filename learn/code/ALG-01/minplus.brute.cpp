#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, a, b, k;
    cin >> n >> m >> a >> b >> k;
    vector<tuple<int, int, long long>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    const long long INF = LLONG_MAX / 4;
    vector<long long> at(n + 1, INF);
    at[a] = 0;
    while (k--) {
        vector<long long> next(n + 1, INF);
        for (auto [u, v, w] : e)
            if (at[u] < INF) next[v] = min(next[v], at[u] + w);
        at = next;
    }
    cout << (at[b] >= INF ? -1 : at[b]) << "\n";
}
