#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long c[2] = {0, 0};
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        ++c[x & 1];                      // the lowest bit is the parity, also for negative numbers in two's complement
    }
    printf("%lld\n", c[0] * (c[0] - 1) / 2 + c[1] * (c[1] - 1) / 2);
}
