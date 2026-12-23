#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 3>> e(m);
    for (auto& [u, v, w] : e) cin >> u >> v >> w;
    const int D = 600;                                           // far beyond the k-th length for these sizes
    vector<vector<int>> c(D, vector<int>(n, 0));                 // walks of length exactly d ending at v, capped at k
    c[0][0] = 1;
    int found = 0;
    for (int d = 0; d < D && found < k; ++d) {
        if (d)
            for (auto [u, v, w] : e)
                if (d >= w) c[d][v] = min(k, c[d][v] + c[d - w][u]);
        for (int i = 0; i < c[d][n - 1] && found < k; ++i) cout << d << " ", ++found;
    }
    while (found++ < k) cout << -1 << " ";
    cout << "\n";
}
