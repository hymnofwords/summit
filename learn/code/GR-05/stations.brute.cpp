// Brute force: choose which villages get a station (every subset), then price the rest by Prim on the cables.
// A village without a station must be reached by cables from one with a station.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> c(n);
    for (auto& x : c) cin >> x;
    const long long INF = 1e18;
    vector<vector<long long>> w(n, vector<long long>(n, INF));
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long x;
        cin >> a >> b >> x;
        --a, --b;
        w[a][b] = w[b][a] = min(w[a][b], x);
    }
    long long best = INF;
    for (int mask = 1; mask < (1 << n); ++mask) {
        // Prim from all stations at once: the stations cost c, then connect the others by the cheapest cable into the set
        long long cost = 0;
        vector<bool> in(n, false);
        for (int v = 0; v < n; ++v)
            if (mask >> v & 1) in[v] = true, cost += c[v];
        for (;;) {
            long long bw = INF;
            int bv = -1;
            for (int v = 0; v < n; ++v)
                if (!in[v])
                    for (int u = 0; u < n; ++u)
                        if (in[u] && w[u][v] < bw) bw = w[u][v], bv = v;
            if (bv < 0) break;
            in[bv] = true;
            cost += bw;
        }
        bool all = true;
        for (int v = 0; v < n; ++v) all = all && in[v];
        if (all) best = min(best, cost);
    }
    cout << best << "\n";
}
