// Cutting a rod, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> price(n + 1, 0), best(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &price[i]);
    // [region snippet]
    for (int len = 1; len <= n; ++len)
        for (int first = 1; first <= len; ++first)
            best[len] = max(best[len], price[first] + best[len - first]);
    // [endregion]
    printf("%lld\n", best[n]);
}
