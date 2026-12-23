// Rebates, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long c;
        scanf("%d %d %lld", &a, &b, &c);
        adj[a].push_back({b, c});
    }
    // [region snippet]
    const long long INF = LLONG_MAX / 4;
    vector<long long> d(n + 1, INF);
    vector<char> in(n + 1, 0);
    queue<int> q;
    d[1] = 0;
    q.push(1);
    in[1] = 1;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        in[v] = 0;
        for (auto [u, c] : adj[v])
            if (d[v] + c < d[u]) {
                d[u] = d[v] + c;
                if (!in[u]) in[u] = 1, q.push(u);
            }
    }
    // [endregion]
    printf("%lld\n", d[n] >= INF ? -1 : d[n]);
}
