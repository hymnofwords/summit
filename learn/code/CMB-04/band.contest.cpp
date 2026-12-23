#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// permutations of 1..n with |p[i] - i| <= d for every i, modulo 1e9+7
long long bandPermutations(int n, int d) {
    const long long MOD = 1000000007;
    int w = 2 * d + 1;
    vector<long long> dp(1 << w, 0);
    // bit b of the mask: value i - d + b is already used (values below 1 count as used)
    int start = (1 << d) - 1;
    dp[start] = 1;
    for (int i = 1; i <= n; ++i) {
        vector<long long> next(1 << w, 0);
        for (int mask = 0; mask < (1 << w); ++mask) {
            if (!dp[mask]) continue;
            for (int b = 0; b < w; ++b) {
                int value = i - d + b;
                if (value < 1 || value > n || (mask >> b & 1)) continue;
                int used = mask | (1 << b);
                if (!(used & 1)) continue;            // value i - d would never be placed
                int shifted = used >> 1;
                next[shifted] = (next[shifted] + dp[mask]) % MOD;
            }
        }
        dp = next;
    }
    long long total = 0;
    int finish = (1 << d) - 1;                        // exactly the values up to n are used
    total = dp[finish];
    return total;
}
// [endregion]
int main() {
    int n, d;
    cin >> n >> d;
    cout << bandPermutations(n, d) << "\n";
}
