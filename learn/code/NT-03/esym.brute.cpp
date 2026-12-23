#include <bits/stdc++.h>
using namespace std;
typedef __int128 L;
int main() {
    int n, K;
    scanf("%d %d", &n, &K);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    const long long MOD = 1000000007;
    vector<L> e(K + 1, 0);
    for (int mask = 1; mask < (1 << n); ++mask) {          // every subset, the product reduced step by step
        int size = __builtin_popcount(mask);
        if (size > K) continue;
        L prod = 1;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { prod = prod * (((a[i] % MOD) + MOD) % MOD) % MOD; }
        e[size] = (e[size] + prod) % MOD;
    }
    for (int j = 1; j <= K; ++j) printf("%lld%c", (long long)e[j], j < K ? ' ' : '\n');
}
