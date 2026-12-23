// Brute force: Bellman-Ford, relaxing every ferry until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    const long long INF = 1e18;
    vector<long long> d(n + 1, INF);
    d[1] = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (auto& x : e) if (d[x[0]] < INF && d[x[0]] + x[2] < d[x[1]]) { d[x[1]] = d[x[0]] + x[2]; changed = true; }
    }
    cout << (d[n] == INF ? -1 : d[n]) << "\n";
}
