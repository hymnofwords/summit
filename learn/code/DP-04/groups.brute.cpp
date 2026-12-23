#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto& row : c) for (auto& x : row) cin >> x;
    vector<int> g(n, 0);
    long long best = LLONG_MIN;
    function<void(int, int)> go = [&](int i, int used) {
        if (i == n) {
            long long s = 0;
            for (int a = 0; a < n; ++a) for (int b = 0; b < a; ++b) if (g[a] == g[b]) s += c[a][b];
            best = max(best, s);
            return;
        }
        for (int k = 0; k <= used; ++k) g[i] = k, go(i + 1, max(used, k + 1));
    };
    go(0, 0);
    cout << best << "\n";
}
