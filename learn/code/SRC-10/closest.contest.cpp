#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest squared distance between two of the points
ll closest(vector<pair<ll, ll>> p) {
    sort(p.begin(), p.end());
    ll best = LLONG_MAX;
    function<void(int, int)> solve = [&](int lo, int hi) {
        auto byY = [](auto& a, auto& b) { return a.second < b.second; };
        if (hi - lo < 2) return;
        int mid = (lo + hi) / 2;
        ll line = p[mid].first;
        solve(lo, mid), solve(mid, hi);
        inplace_merge(p.begin() + lo, p.begin() + mid, p.begin() + hi, byY);
        vector<pair<ll, ll>> strip;
        for (int i = lo; i < hi; ++i) {
            ll dx = p[i].first - line;
            if (dx * dx >= best) continue;
            for (int k = (int)strip.size() - 1; k >= 0; --k) {
                ll dy = p[i].second - strip[k].second;
                if (dy * dy >= best) break;          // strip is in y order, so earlier ones are farther
                ll ddx = p[i].first - strip[k].first;
                best = min(best, ddx * ddx + dy * dy);
            }
            strip.push_back(p[i]);
        }
    };
    solve(0, p.size());
    return best;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    cout << closest(p) << "\n";
}
