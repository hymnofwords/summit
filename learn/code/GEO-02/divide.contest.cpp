#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// the same answer by divide and conquer: solve halves, then check the middle strip
ll solve(vector<pair<ll, ll>>& p, int lo, int hi) {                // leaves p[lo, hi) sorted by y
    if (hi - lo < 2) return LLONG_MAX;
    int mid = (lo + hi) / 2;
    ll midX = p[mid].first;                                      // read before the halves are reordered
    ll best = min(solve(p, lo, mid), solve(p, mid, hi));
    auto byY = [](auto& a, auto& b) { return a.second < b.second; };
    inplace_merge(p.begin() + lo, p.begin() + mid, p.begin() + hi, byY);
    vector<pair<ll, ll>> strip;
    for (int i = lo; i < hi; ++i) {
        auto [x, y] = p[i];
        if ((x - midX) * (x - midX) >= best) continue;
        for (int j = (int)strip.size() - 1; j >= 0; --j) {
            ll dx = x - strip[j].first, dy = y - strip[j].second;
            if (dy * dy >= best) break;                          // everything earlier is lower still
            best = min(best, dx * dx + dy * dy);
        }
        strip.push_back(p[i]);
    }
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end());
    cout << solve(p, 0, n) << "\n";
}
