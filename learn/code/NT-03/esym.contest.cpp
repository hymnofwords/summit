// Sums of products over k-element subsets, contest version: the Mint type from the last section.
#include <bits/stdc++.h>
using namespace std;

// [region snippet]
struct Mint {
    static constexpr long long MOD = 1000000007;
    long long v = 0;
    Mint() = default;
    Mint(long long x) : v(((x % MOD) + MOD) % MOD) {}
    Mint& operator+=(Mint o) { v += o.v; if (v >= MOD) v -= MOD; return *this; }
    Mint& operator*=(Mint o) { v = v * o.v % MOD; return *this; }
    friend Mint operator+(Mint a, Mint b) { return a += b; }
    friend Mint operator*(Mint a, Mint b) { return a *= b; }
};
// [endregion]

int main() {
    int n, K;
    scanf("%d %d", &n, &K);
    vector<Mint> e(K + 1);
    e[0] = 1;
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        Mint a(x);
        for (int j = K; j >= 1; --j) e[j] += a * e[j - 1];
    }
    for (int j = 1; j <= K; ++j) printf("%lld%c", e[j].v, j < K ? ' ' : '\n');
}
