#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    // [region snippet]
    long long cnt = 0, sum = 0;
    unsigned largest = 0;
    for (unsigned m = 0; m < (1u << n); ++m)
        if (popcount(m) == k) ++cnt, sum += m, largest = m;
    printf("%lld %lld %u\n", cnt, sum, largest);
    // [endregion]
}
