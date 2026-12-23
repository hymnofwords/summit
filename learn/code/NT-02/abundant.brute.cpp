#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    int c = 0;
    for (int k = 1; k <= n; ++k) {
        long long s = 0;
        for (int d = 1; d <= k; ++d) if (k % d == 0) s += d;
        c += s > 2LL * k;
    }
    printf("%d\n", c);
}
