// Input: n k a b. A coin shows heads with probability a/b. Output: chance of exactly k heads in n tosses, mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
// [region solve]
long long exactlyHeads(int n, int k, long long a, long long b) {
    long long p = a % MOD * power(b, MOD - 2) % MOD;   // the fraction a/b as a residue
    long long q = (1 - p + MOD) % MOD;
    vector<long long> dp(n + 1, 0);                    // dp[h] = chance of h heads so far
    dp[0] = 1;
    for (int toss = 0; toss < n; ++toss)
        for (int h = toss + 1; h >= 0; --h)
            dp[h] = (dp[h] * q + (h ? dp[h - 1] * p : 0)) % MOD;
    return k <= n ? dp[k] : 0;
}
// [endregion]
int main() {
    int n, k; long long a, b;
    cin >> n >> k >> a >> b;
    cout << exactlyHeads(n, k, a, b) << "\n";
}
