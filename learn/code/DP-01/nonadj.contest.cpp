// Best pick with no two neighbours, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    long long twoBack = 0, oneBack = 0;                    // best sums for the first i - 2 and i - 1 numbers
    for (int i = 0; i < n; ++i) {
        long long x;
        scanf("%lld", &x);
        long long now = max(oneBack, twoBack + x);
        twoBack = oneBack;
        oneBack = now;
    }
    // [endregion]
    printf("%lld\n", oneBack);
}
