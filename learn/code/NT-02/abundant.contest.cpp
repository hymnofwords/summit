// Abundant numbers, contest version: add every divisor to all its multiples.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<long long> sigma(n + 1, 0);
    for (int d = 1; d <= n; ++d)
        for (int m = d; m <= n; m += d) sigma[m] += d;
    int count = 0;
    for (int k = 1; k <= n; ++k) count += sigma[k] > 2LL * k;
    // [endregion]
    printf("%d\n", count);
}
