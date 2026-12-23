#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// best total value with total weight <= cap, n up to about 40, weights up to 1e12
using Front = vector<pair<ll, ll>>;                       // (weight, value), both strictly increasing
Front build(const vector<ll>& w, const vector<ll>& v, int lo, int hi, ll cap) {
    Front f{{0, 0}};
    for (int i = lo; i < hi; ++i) {
        Front shifted, merged;
        for (auto [a, b] : f)
            if (a + w[i] <= cap) shifted.push_back({a + w[i], b + v[i]});
        merge(f.begin(), f.end(), shifted.begin(), shifted.end(), back_inserter(merged));
        f.clear();
        for (auto [a, b] : merged) {                      // drop dominated states
            if (!f.empty() && b <= f.back().second) continue;
            if (!f.empty() && a == f.back().first) f.pop_back();
            f.push_back({a, b});
        }
    }
    return f;
}
ll bestValue(const vector<ll>& w, const vector<ll>& v, ll cap) {
    int n = w.size();
    Front A = build(w, v, 0, n / 2, cap), B = build(w, v, n / 2, n, cap);
    ll best = 0;
    int j = (int)B.size() - 1;
    for (auto [a, b] : A) {                               // a grows, so the partner only moves down
        while (j >= 0 && a + B[j].first > cap) --j;
        if (j < 0) break;
        best = max(best, b + B[j].second);
    }
    return best;
}
// [endregion]
int main() {
    int n;
    ll cap;
    cin >> n >> cap;
    vector<ll> w(n), v(n);
    for (int i = 0; i < n; ++i) cin >> w[i] >> v[i];
    cout << bestValue(w, v, cap) << "\n";
}
