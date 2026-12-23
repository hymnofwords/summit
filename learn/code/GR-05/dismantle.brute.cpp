// Brute force: closed = m - (n - 1) and saved = all upkeep minus the cheapest network, found by Prim.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    const long long INF = 1e18;
    vector<vector<long long>> w(n + 1, vector<long long>(n + 1, INF));
    long long all = 0;
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long x;
        cin >> a >> b >> x;
        all += x;
        if (a != b) w[a][b] = w[b][a] = min(w[a][b], x);
    }
    vector<long long> d(n + 1, INF);
    vector<bool> in(n + 1, false);
    d[1] = 0;
    long long t = 0;
    for (int it = 0; it < n; ++it) {
        int v = -1;
        for (int i = 1; i <= n; ++i)
            if (!in[i] && (v < 0 || d[i] < d[v])) v = i;
        in[v] = true;
        t += d[v];
        for (int i = 1; i <= n; ++i)
            if (!in[i]) d[i] = min(d[i], w[v][i]);
    }
    printf("%d %lld\n", m - (n - 1), all - t);
}
