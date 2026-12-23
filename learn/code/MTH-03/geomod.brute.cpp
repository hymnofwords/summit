#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;
// The sum is the top-right entry of a 2x2 matrix power: [[r, 1], [0, 1]]^n applied to (0, 1)... done with matrices.
struct Mat { ll a, b, c, d; };
Mat mul(const Mat& x, const Mat& y, ll m) {
    return {(ll)(((lll)x.a * y.a + (lll)x.b * y.c) % m), (ll)(((lll)x.a * y.b + (lll)x.b * y.d) % m),
            (ll)(((lll)x.c * y.a + (lll)x.d * y.c) % m), (ll)(((lll)x.c * y.b + (lll)x.d * y.d) % m)};
}
int main() {
    ll r, n, m;
    scanf("%lld %lld %lld", &r, &n, &m);
    // state (S_k, 1) with S_{k+1} = r * S_k + 1  ->  matrix [[r, 1], [0, 1]]
    Mat result = {1 % m, 0, 0, 1 % m}, base = {r % m, 1 % m, 0, 1 % m};
    ll e = n;
    while (e > 0) {
        if (e & 1) result = mul(result, base, m);
        base = mul(base, base, m);
        e >>= 1;
    }
    printf("%lld\n", result.b % m);      // S_n starting from S_0 = 0: entry (0, 1) of M^n
}
