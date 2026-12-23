// chain: T values of n. For each, print (1*2*3 + 2*3*4 + ... + n(n+1)(n+2)) mod 1000000007.
// The sum equals n(n+1)(n+2)(n+3) / 4, because i(i+1)(i+2) = [i(i+1)(i+2)(i+3) - (i-1)i(i+1)(i+2)] / 4.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    const ll M = 1000000007LL;
    int T;
    scanf("%d", &T);
    while (T--) {
        ll n;
        scanf("%lld", &n);
        ll f[4] = {n, n + 1, n + 2, n + 3};
        for (ll& x : f)
            if (x % 4 == 0) { x /= 4; break; }          // one of four consecutive numbers is a multiple of 4
        ll result = 1;
        for (ll x : f) result = result * (x % M) % M;
        printf("%lld\n", result);
    }
}
