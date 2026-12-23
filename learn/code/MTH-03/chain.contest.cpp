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
        ll a = n, b = n + 1, c = n + 2, d = n + 3;
        if (a % 4 == 0) a /= 4; else if (b % 4 == 0) b /= 4; else if (c % 4 == 0) c /= 4; else d /= 4;
        printf("%lld\n", a % M * (b % M) % M * (c % M) % M * (d % M) % M);
    }
}
