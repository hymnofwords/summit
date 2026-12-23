#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    cin >> n;
    vector<int> f(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> f[i];
    cin >> q;
    // [region snippet]
    // no table: answer all queries together, one bit of k per round
    vector<pair<int, long long>> ask(q);
    for (auto& [x, k] : ask) cin >> x >> k;
    vector<int> jump = f, next(n + 1);
    for (int j = 0; j < 60; ++j) {
        for (auto& [x, k] : ask)
            if (k >> j & 1) x = jump[x];
        for (int v = 1; v <= n; ++v) next[v] = jump[jump[v]];
        jump.swap(next);
    }
    for (auto [x, k] : ask) cout << x << "\n";
    // [endregion]
}
