#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, m, s, MOD = 998244353;
    cin >> n >> m >> s;
    long long ways = 0, all = 0;
    function<void(int, long long)> go = [&](int i, long long t) {
        if (i == n) { all++; ways += t == s; return; }
        for (int f = 1; f <= m; ++f) go(i + 1, t + f);
    };
    go(0, 0);
    long long inv = 1, b = all % MOD;
    for (long long e = MOD - 2; e; e >>= 1, b = b * b % MOD) if (e & 1) inv = inv * b % MOD;
    cout << ways % MOD << " " << ways % MOD * inv % MOD << "\n";
}
