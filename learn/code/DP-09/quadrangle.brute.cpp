#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    for (int j = 0; j < n; ++j)
        for (int i = j; i < n; ++i) cin >> w[j][i];
    bool ok = true;
    for (int a = 0; a < n; ++a)
        for (int b = a; b < n; ++b)
            for (int c = b; c < n; ++c)
                for (int d = c; d < n; ++d)
                    if (w[a][c] + w[b][d] > w[a][d] + w[b][c]) ok = false;
    cout << (ok ? "YES" : "NO") << "\n";
}
