#include <bits/stdc++.h>
using namespace std;
int main() {
    long long m;
    int n;
    scanf("%lld %d", &m, &n);
    __int128 total = 0;                                   // exact running sum, never reduced
    int zeros = 0;
    for (int i = 0; i < n; ++i) {
        long long t;
        scanf("%lld", &t);
        total += t;
        __int128 r = total % m;
        if (r < 0) r += m;
        zeros += r == 0;
    }
    __int128 r = total % m;
    if (r < 0) r += m;
    printf("%lld %d\n", (long long)r, zeros);
}
