// Brute force: go through all buses again and again until no arrival time improves.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<long long, 4>> e(m);
    for (auto& x : e) cin >> x[0] >> x[1] >> x[2] >> x[3];
    const long long INF = 4e18;
    vector<long long> best(n + 1, INF);
    best[1] = 0;
    for (bool ch = true; ch;) {
        ch = false;
        for (auto& x : e) if (best[x[0]] <= x[2] && x[3] < best[x[1]]) { best[x[1]] = x[3]; ch = true; }
    }
    cout << (best[n] == INF ? -1 : best[n]) << "\n";
}
