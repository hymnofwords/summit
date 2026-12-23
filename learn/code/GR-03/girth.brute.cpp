#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m, best = -1;
    cin >> n >> m;
    vector<vector<char>> has(n, vector<char>(n, 0));
    while (m--) {
        int a, b;
        cin >> a >> b;
        has[a][b] = has[b][a] = 1;
    }
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    do
        for (int k = 3; k <= n; ++k) {
            bool ok = has[p[k - 1]][p[0]];
            for (int i = 1; i < k; ++i) ok &= has[p[i - 1]][p[i]];
            if (ok && (best < 0 || k < best)) best = k;
        }
    while (next_permutation(p.begin(), p.end()));
    cout << best << "\n";
}
