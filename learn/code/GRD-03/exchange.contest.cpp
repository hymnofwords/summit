#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// most intervals [l, r) that can be chosen without overlap: take the one that ends first
int mostIntervals(vector<pair<int, int>> a) {
    sort(a.begin(), a.end(), [](auto& x, auto& y) { return x.second < y.second; });
    int count = 0, free = INT_MIN;
    for (auto [l, r] : a)
        if (l >= free) ++count, free = r;
    return count;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (auto& [x, y] : a) cin >> x >> y;
    cout << mostIntervals(a) << "\n";
}
