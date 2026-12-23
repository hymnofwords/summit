#include <bits/stdc++.h>
using namespace std;
typedef __int128 L;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int k;
        long long n;
        scanf("%d %lld", &k, &n);
        L N = n, ans;                                      // exact integer formulas: the division is always exact
        if (k == 1) ans = N * (N + 1) / 2;
        else if (k == 2) ans = N * (N + 1) * (2 * N + 1) / 6;
        else { L t = N * (N + 1) / 2; ans = t * t; }
        printf("%lld\n", (long long)(ans % 1000000007));
    }
}
