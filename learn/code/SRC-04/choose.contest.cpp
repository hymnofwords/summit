#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k, m;
    scanf("%d %d %d", &n, &k, &m);
    // f[v][j][r] = ways to choose j numbers from v..n with sum = r (mod m)
    vector<vector<vector<ll>>> f(n + 2, vector<vector<ll>>(k + 1, vector<ll>(m, 0)));
    f[n + 1][0][0] = 1;
    for (int v = n; v >= 1; --v)
        for (int j = 0; j <= k; ++j)
            for (int r = 0; r < m; ++r) {
                ll w = f[v + 1][j][r];
                if (j > 0) w += f[v + 1][j - 1][((r - v) % m + m) % m];
                f[v][j][r] = w;
            }
    ll total = f[1][k][0];
    printf("%lld\n", total);
    if (total == 0) { puts("-1"); return 0; }
    int r = 0, cur = 1;
    for (int j = k; j >= 1; --j) {                    // pick the smallest next value that can still be completed
        for (int v = cur; v <= n; ++v) {
            int nr = ((r - v) % m + m) % m;
            if (f[v + 1][j - 1][nr] > 0) {
                printf("%d%c", v, j > 1 ? ' ' : '\n');
                r = nr;
                cur = v + 1;
                break;
            }
        }
    }
}
