#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    static char buf[300000];
    scanf("%s", buf);
    int n = strlen(buf), parity = 0;
    ll moves = 0;
    for (int i = 0; i < n; ++i) {
        parity ^= buf[i] - '0';
        if (i + 1 < n) moves += parity;                        // the boundary after cell i is crossed when the prefix has an odd number of ones
    }
    if (parity) printf("-1\n");
    else printf("%lld\n", moves);
}
