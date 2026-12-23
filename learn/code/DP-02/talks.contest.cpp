// Talk schedule, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long g;
    scanf("%d %lld", &n, &g);
    // [region snippet]
    vector<array<long long, 3>> t(n);                       // {end, start, profit}
    for (auto& x : t) scanf("%lld %lld %lld", &x[1], &x[0], &x[2]);
    sort(t.begin(), t.end());
    vector<long long> ends(n), best(n + 1, 0);
    for (int i = 0; i < n; ++i) ends[i] = t[i][0];
    for (int i = 1; i <= n; ++i) {
        int before = upper_bound(ends.begin(), ends.end(), t[i - 1][1] - g) - ends.begin();
        best[i] = max(best[i - 1], best[before] + t[i - 1][2]);
    }
    // [endregion]
    printf("%lld\n", best[n]);
}
