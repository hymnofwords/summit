// "Committee with a rule", contest version: a Pascal table instead of a formula.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Pascal's triangle: C[n][k] for 0 <= k <= n <= 66 fits in a signed 64-bit integer.
const int MAXN = 66;
ll C[MAXN + 1][MAXN + 1];
void buildPascal() {
    for (int n = 0; n <= MAXN; n++) {
        C[n][0] = C[n][n] = 1;
        for (int k = 1; k < n; k++) C[n][k] = C[n - 1][k - 1] + C[n - 1][k];
    }
}
ll binom(int n, int k) { return (k < 0 || k > n) ? 0 : C[n][k]; }
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    buildPascal();
    int t; cin >> t;
    while (t--) {
        int s, j, k; cin >> s >> j >> k;
        cout << binom(s + j, k) - binom(s, k) - binom(j, k) << '\n';
    }
}
