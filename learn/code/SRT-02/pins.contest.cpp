#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<pair<int, int>> v(n);                               // store (r, l) so that the default sort orders by right end
    for (auto& [r, l] : v) scanf("%d %d", &l, &r);
    sort(v.begin(), v.end());
    int pins = 0;
    long long last = LLONG_MIN;
    for (auto [r, l] : v)
        if (l > last) { last = r; ++pins; }
    printf("%d\n", pins);
    // [endregion]
}
