#include <bits/stdc++.h>
using namespace std;
int n, k;
long long go(int left, int last) {
    if (left == 0) return 1;
    long long total = 0;
    for (int p = 1; p <= k && p <= left; ++p) if (p != last) total += go(left - p, p);
    return total;
}
int main() {
    scanf("%d %d", &n, &k);
    printf("%lld\n", go(n, 0) % 1000000007);
}
