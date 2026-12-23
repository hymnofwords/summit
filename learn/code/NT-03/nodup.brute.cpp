#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;
int k, n;
ll countAll(int pos, int last) {                           // really enumerates the strings when there are few
    if (pos == n) return 1;
    ll c = 0;
    for (int l = 0; l < k; ++l) if (l != last) c += countAll(pos + 1, l);
    return c;
}
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll kk; unsigned long long nn;
        scanf("%lld %llu", &kk, &nn);
        double size = pow((double)kk, (double)nn);
        if (size <= 3e5) {
            k = (int)kk; n = (int)nn;
            printf("%lld\n", countAll(0, -1) % MOD);
        } else {                                           // otherwise multiply one letter at a time
            ll r = kk % MOD;
            for (unsigned long long i = 1; i < nn; ++i) r = r * ((kk - 1) % MOD) % MOD;
            printf("%lld\n", r);
        }
    }
}
