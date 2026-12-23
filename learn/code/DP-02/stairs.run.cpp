#include <bits/stdc++.h>
using namespace std;
// Additions made by the direct sum and by the prefix sums, with a check that both give the same answer (small n).
const long long MOD = 998244353;
int main() {
    printf("| n | k | additions, direct sum (about n * k) | additions with prefix sums (about 2 n) |\n|---:|---:|---:|---:|\n");
    for (auto [n, k] : vector<pair<int, int>>{{1000, 10}, {100000, 100}, {1000000, 1000}, {1000000, 1000000}}) {
        long long direct = 0;
        for (int i = 1; i <= n; ++i) direct += min(i, k);
        printf("| %d | %d | %lld | %d |\n", n, k, direct, 2 * n);
    }
    int n = 2000, k = 37;
    vector<long long> a(n + 1, 0), b(n + 1, 0), pre(n + 2, 0);
    a[0] = b[0] = 1, pre[1] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = max(0, i - k); j < i; ++j) a[i] = (a[i] + a[j]) % MOD;
        b[i] = (pre[i] - pre[max(0, i - k)] + MOD) % MOD;
        pre[i + 1] = (pre[i] + b[i]) % MOD;
    }
    printf("\nCheck for n = %d, k = %d: direct sum gives %lld, prefix sums give %lld.\n", n, k, a[n], b[n]);
}
