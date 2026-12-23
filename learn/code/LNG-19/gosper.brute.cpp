#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    long long cnt = 0, sum = 0;
    unsigned largest = 0;
    for (unsigned m = 0; m < (1u << n); ++m) {
        int bits = 0;
        for (int i = 0; i < n; ++i) bits += (m >> i) & 1;
        if (bits == k) ++cnt, sum += m, largest = m;
    }
    printf("%lld %lld %u\n", cnt, sum, largest);
}
