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
    for (auto& e : edges) cin >> e.u >> e.v >> e.c, --e.u, --e.v;
    int side = 0;
    cout << minCut(n, edges, 0, n - 1, &side) << "\n";
    for (int u = 0; u < n; ++u)
        if (side >> u & 1) cout << u + 1 << " ";
    cout << "\n";
}
