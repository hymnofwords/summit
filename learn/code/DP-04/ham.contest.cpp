#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b, --a, --b;
    // [region snippet]
    const int MOD = 1000000007;
    vector<int> in(n, 0);                          // bit u of in[v]: there is an edge u -> v
    vector<vector<int>> mult(n, vector<int>(n, 0));
    for (auto [a, b] : e) in[b] |= 1 << a, ++mult[a][b];
    vector<int> dp((size_t)(1 << n) * n, 0);
    dp[(size_t)1 * n] = 1;
    for (int s = 3; s < (1 << n); s += 2)
        for (int v = 1; v < n; ++v) {
            if (!(s >> v & 1) || (v == n - 1 && s != (1 << n) - 1)) continue;
            long long sum = 0;
            for (int f = in[v] & s; f; f &= f - 1) {
                int u = __builtin_ctz(f);
                sum += (long long)dp[(size_t)(s ^ 1 << v) * n + u] * mult[u][v] % MOD;
            }
            dp[(size_t)s * n + v] = sum % MOD;
        }
    // [endregion]
    cout << (n == 1 ? 1 : dp[(size_t)((1 << n) - 1) * n + n - 1]) << "\n";
}
