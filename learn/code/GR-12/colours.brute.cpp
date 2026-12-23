#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<array<int, 4>> e(m);
    for (auto& [u, v, w, c] : e) cin >> u >> v >> w >> c;
    const int D = 200;                                           // weights are 1..5 and at most 18 states
    vector<vector<array<char, 4>>> can(D, vector<array<char, 4>>(n, {0, 0, 0, 0}));
    can[0][0][3] = 1;
    for (int d = 0; d < D; ++d) {
        for (auto [u, v, w, c] : e)
            if (d >= w)
                for (int last = 0; last < 4; ++last)
                    if (last != c && can[d - w][u][last]) can[d][v][c] = 1;
        for (int c = 0; c < 4; ++c)
            if (can[d][n - 1][c]) {
                cout << d << "\n";
                return 0;
            }
    }
    cout << -1 << "\n";
}
