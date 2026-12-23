// Even shares, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    const long long MOD = 998244353;
    // [region snippet]
    vector<long long> ways(m, 0), next;
    ways[0] = 1;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        next = ways;
        for (int r = 0; r < m; ++r) next[(r + x) % m] = (next[(r + x) % m] + ways[r]) % MOD;
        ways = next;
    }
    // [endregion]
    printf("%lld\n", ways[0]);
}
