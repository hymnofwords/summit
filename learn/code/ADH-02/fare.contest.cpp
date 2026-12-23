#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    long long s = 0;
    for (int i = 1; i <= n; ++i) {
        int z, h; scanf("%d %d", &z, &h);
        long long p = 2 + z;
        if ((h >= 7 && h <= 9) || (h >= 16 && h <= 18)) p = p * 3 / 2;
        if (i >= 4) p /= 2;
        s += p;
    }
    printf("%lld\n", min(s, 25LL));
}
