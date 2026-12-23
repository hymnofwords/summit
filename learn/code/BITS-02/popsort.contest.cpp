// Sort by number of ones, contest version: sort pairs (popcount, value).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<pair<int, unsigned long long>> a(n);
    for (auto& [c, v] : a) { scanf("%llu", &v); c = popcount(v); }   // popcount from <bit>
    sort(a.begin(), a.end());                                         // pairs compare by the first, then the second
    // [endregion]
    for (int i = 0; i < n; ++i) printf("%llu%c", a[i].second, i + 1 < n ? ' ' : '\n');
}
