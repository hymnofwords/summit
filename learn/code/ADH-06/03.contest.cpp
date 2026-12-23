#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n log n). Sort by w + s (top first), sweep the load downwards.
int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> a(n);                 // (w + s, w)
    for (auto& [key, w] : a) { long long s; cin >> w >> s; key = w + s; }
    ranges::sort(a);
    long long above = 0, worst = LLONG_MIN;
    for (auto [key, w] : a) worst = max(worst, above - (key - w)), above += w;
    cout << worst << '\n';
}
// [endregion]
