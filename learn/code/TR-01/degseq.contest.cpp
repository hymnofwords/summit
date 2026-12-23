// Degrees of a tree, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    long long sum = 0;
    int leaves = 0;
    bool positive = true;
    for (int i = 0; i < n; ++i) {
        long long d;
        scanf("%lld", &d);
        sum += d;
        leaves += d == 1;
        if (d < 1) positive = false;
    }
    // [region snippet]
    bool ok = n == 1 ? sum == 0 : (positive && sum == 2LL * (n - 1));
    // [endregion]
    if (ok) printf("YES %d\n", leaves); else puts("NO");
}
