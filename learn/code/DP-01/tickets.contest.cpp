// Cheapest travel passes, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> day(n);
    for (auto& d : day) scanf("%lld", &d);
    long long c1, c7, c30;
    scanf("%lld %lld %lld", &c1, &c7, &c30);
    // [region snippet]
    vector<long long> cost(n + 1, 0);
    int from7 = 0, from30 = 0;
    for (int i = 1; i <= n; ++i) {
        long long today = day[i - 1];
        while (day[from7] <= today - 7) ++from7;
        while (day[from30] <= today - 30) ++from30;
        cost[i] = min({cost[i - 1] + c1, cost[from7] + c7, cost[from30] + c30});
    }
    // [endregion]
    printf("%lld\n", cost[n]);
}
