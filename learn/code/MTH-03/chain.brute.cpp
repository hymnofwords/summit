#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Different route: multiply the four numbers modulo M, then multiply by the inverse of 4 (250000002).
int main() {
    const ll M = 1000000007LL, INV4 = 250000002LL;
    int T;
    scanf("%d", &T);
    while (T--) {
        ll n;
        scanf("%lld", &n);
        ll p = n % M * ((n + 1) % M) % M * ((n + 2) % M) % M * ((n + 3) % M) % M;
        printf("%lld\n", p * INV4 % M);
    }
}
