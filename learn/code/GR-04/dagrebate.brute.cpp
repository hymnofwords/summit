// Brute force: Bellman-Ford, relaxing every road until nothing changes.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<long long, 3>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2];
    const long long INF = 4e18;
    vector<long long> d(n + 1, INF);
    d[1] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (auto& x : e) if (d[x[0]] < INF && d[x[0]] + x[2] < d[x[1]]) { d[x[1]] = d[x[0]] + x[2]; ch = true; }
    }
    cout << (d[n] == INF ? -1 : d[n]) << "\n";
}
