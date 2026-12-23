#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n log n). Sorted points against sorted reflections: equal lists or no mirror.
int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    ranges::sort(p);
    p.erase(unique(p.begin(), p.end()), p.end());
    long long s = p.front().first + p.back().first;
    auto q = p;
    for (auto& [x, y] : q) x = s - x;
    ranges::sort(q);
    if (p == q) cout << "YES " << s << '\n';
    else cout << "NO\n";
}
// [endregion]
