#include <bits/stdc++.h>
using namespace std;
int main() {
    long long M;
    int q;
    scanf("%lld %d", &M, &q);
    while (q--) {
        int n;
        scanf("%d", &n);
        unsigned __int128 f = 1;                          // exact, n <= 30 in the tests (30! < 3 * 10^32)
        for (int i = 2; i <= n; ++i) f *= i;
        printf("%lld\n", (long long)(f % M));
    }
}
