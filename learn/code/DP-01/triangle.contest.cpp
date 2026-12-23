// Best walk down a triangle, contest version (one row of memory).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<vector<long long>> t(n);
    for (int r = 0; r < n; ++r) {
        t[r].resize(r + 1);
        for (auto& x : t[r]) scanf("%lld", &x);
    }
    // [region snippet]
    vector<long long> best = t[n - 1];                     // best sums from the bottom row
    for (int r = n - 2; r >= 0; --r)
        for (int c = 0; c <= r; ++c)
            best[c] = t[r][c] + max(best[c], best[c + 1]);
    // [endregion]
    printf("%lld\n", best[0]);
}
