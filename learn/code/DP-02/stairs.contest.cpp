// Broken stairs, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, b;
    scanf("%d %d %d", &n, &k, &b);
    const long long MOD = 998244353;
    vector<char> broken(n + 1, 0);
    while (b--) {
        int x;
        scanf("%d", &x);
        broken[x] = 1;
    }
    // [region snippet]
    vector<long long> w(n + 1, 0), pre(n + 2, 0);
    w[0] = 1, pre[1] = 1;
    for (int i = 1; i <= n; ++i) {
        if (!broken[i]) w[i] = (pre[i] - pre[max(0, i - k)] + MOD) % MOD;
        pre[i + 1] = (pre[i] + w[i]) % MOD;
    }
    // [endregion]
    printf("%lld\n", w[n]);
}
