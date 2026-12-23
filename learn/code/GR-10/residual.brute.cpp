#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct E { int u, v; ll c; };
ll minCut(int n, const vector<E>& edges, int s, int t, int* smallest = nullptr) {
    ll best = LLONG_MAX;
    int common = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (!(mask >> s & 1) || (mask >> t & 1)) continue;
        ll value = 0;
        for (auto& e : edges)
            if ((mask >> e.u & 1) && !(mask >> e.v & 1)) value += e.c;
        if (value < best) best = value, common = mask;
        else if (value == best) common &= mask;
    }
    if (smallest) *smallest = common;
    return best;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<E> edges(m);
    vector<ll> flow(m), net(n, 0);
    bool ok = true;
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].c >> flow[i];
        --edges[i].u, --edges[i].v;
        ok = ok && flow[i] >= 0 && flow[i] <= edges[i].c;
        net[edges[i].u] += flow[i], net[edges[i].v] -= flow[i];
    }
    for (int x = 1; x + 1 < n; ++x) ok = ok && net[x] == 0;
    if (!ok) { cout << "INVALID\n"; return 0; }
    cout << (net[0] < minCut(n, edges, 0, n - 1) ? "IMPROVABLE " : "MAXIMUM ") << net[0] << "\n";
}
