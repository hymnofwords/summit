#include <bits/stdc++.h>
using namespace std;
int n;
long long go(int left, int smallest) {                       // choose the next part, larger than the previous one
    if (left == 0) return 1;
    long long total = 0;
    for (int p = smallest; p <= left; ++p) total += go(left - p, p + 1);
    return total;
}
int main() {
    scanf("%d", &n);
    printf("%lld\n", go(n, 1) % 1000000007);
}
