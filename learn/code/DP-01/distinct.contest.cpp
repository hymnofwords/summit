// Sums of different numbers, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    const long long MOD = 1000000007;
    // [region snippet]
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int part = 1; part <= n; ++part)
        for (int s = n; s >= part; --s) ways[s] = (ways[s] + ways[s - part]) % MOD;
    // [endregion]
    printf("%lld\n", ways[n]);
}
