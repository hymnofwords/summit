#include <bits/stdc++.h>
using namespace std;
int n;
vector<long long> p;
// day = next day, holding = we own a share, cooling = we sold yesterday
long long go(int day, bool holding, bool cooling) {          // best money still to be made from here on
    if (day == n) return 0;
    long long best = go(day + 1, holding, false);            // do nothing
    if (!holding && !cooling) best = max(best, -p[day] + go(day + 1, true, false));
    if (holding) best = max(best, p[day] + go(day + 1, false, true));
    return best;
}
int main() {
    scanf("%d", &n);
    p.resize(n);
    for (auto& x : p) scanf("%lld", &x);
    printf("%lld\n", go(0, false, false));
}
