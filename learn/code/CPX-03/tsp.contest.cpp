#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// cheapest tour that starts at city 0, visits every city once and returns
long long tour(const vector<vector<long long>>& w) {
    int n = w.size();
    if (n == 1) return 0;
    const long long INF = LLONG_MAX / 4;
    // best[s][v]: cheapest path 0 -> v that visits exactly the cities of s
    vector<vector<long long>> best(1 << n, vector<long long>(n, INF));
    best[1][0] = 0;
    for (int s = 1; s < (1 << n); ++s)
        for (int v = 0; v < n; ++v) {
            if (best[s][v] >= INF) continue;
            for (int u = 0; u < n; ++u)
                if (!(s >> u & 1))
                    best[s | 1 << u][u] = min(best[s | 1 << u][u], best[s][v] + w[v][u]);
        }
    long long ans = INF;
    for (int v = 1; v < n; ++v) ans = min(ans, best[(1 << n) - 1][v] + w[v][0]);
    return ans;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> w(n, vector<long long>(n));
    for (auto& row : w)
        for (auto& x : row) cin >> x;
    cout << tour(w) << "\n";
}
