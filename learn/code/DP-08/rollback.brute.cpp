#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, -1);
    for (int v = 1; v < n; ++v) cin >> parent[v], --parent[v];
    vector<pair<ll, ll>> line(n);
    vector<ll> x(n);
    for (int v = 0; v < n; ++v) cin >> line[v].first >> line[v].second >> x[v];
    for (int v = 0; v < n; ++v) {
        ll best = LLONG_MAX;
        for (int u = v; u >= 0; u = parent[u]) best = min(best, line[u].first * x[v] + line[u].second);
        cout << best << " ";
    }
    cout << "\n";
}
