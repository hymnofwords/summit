#include <bits/stdc++.h>
using namespace std;
int n;
unsigned req[16];
long long go(int y, unsigned cols, unsigned d1, unsigned d2) {
    if (y == n) return 1;
    long long t = 0;
    unsigned full = (1u << n) - 1;
    unsigned fr = ~(cols | d1 | d2) & full;
    if (req[y]) fr &= req[y];
    while (fr) {
        unsigned b = fr & (0u - fr);
        fr ^= b;
        t += go(y + 1, cols | b, ((d1 | b) << 1) & full, (d2 | b) >> 1);
    }
    return t;
}
int main() {
    scanf("%d", &n);
    unsigned seen = 0;
    bool bad = false;
    for (int y = 0; y < n; ++y) {
        char buf[64];
        scanf("%s", buf);
        for (int x = 0; x < n; ++x)
            if (buf[x] == 'Q') {
                if (req[y]) bad = true;
                req[y] = 1u << x;
                if (seen >> x & 1) bad = true;
                seen |= 1u << x;
            }
    }
    printf("%lld\n", bad ? 0LL : go(0, 0, 0, 0));
}
