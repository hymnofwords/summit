#include <bits/stdc++.h>
using namespace std;
int main() {
    int L, n;
    scanf("%d %d", &L, &n);
    // [region snippet]
    vector<pair<int, int>> v(n);
    for (auto& [l, r] : v) scanf("%d %d", &l, &r);
    sort(v.begin(), v.end());
    int i = 0, picks = 0;
    long long reach = 0, best = -1;
    bool first = true;
    while (true) {
        best = -1;
        while (i < n && v[i].first <= reach) best = max<long long>(best, v[i++].second);
        if (first ? best < 0 : best <= reach) { puts("-1"); return 0; }
        first = false;
        ++picks;
        reach = best;
        if (reach >= L) break;
    }
    printf("%d\n", picks);
    // [endregion]
}
