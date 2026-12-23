// Brute force: all-pairs distances.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    const int INF = 1000;
    vector<vector<int>> d(n + 1, vector<int>(n + 1, INF));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        d[a][b] = d[b][a] = 1;
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    long long ans = 0;
    for (int a = 1; a <= n; ++a)
        for (int b = a + 1; b <= n; ++b)
            if (d[a][b] % 3 == 0) ++ans;
    cout << ans << "\n";
}
