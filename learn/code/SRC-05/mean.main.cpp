#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region check]
// is there a block of at least L neighbours with a sum >= 0?
bool hasGoodBlock(const vector<double>& c, int L) {
    double prefix = 0, before = 0, lowest = 0;        // lowest = smallest prefix that is at least L back
    for (int i = 0; i < (int)c.size(); ++i) {
        prefix += c[i];
        if (i >= L) before += c[i - L], lowest = min(lowest, before);
        if (i + 1 >= L && prefix - lowest >= 0) return true;
    }
    return false;
}
double bestAverage(const vector<ll>& a, int L) {
    double lo = (double)*min_element(a.begin(), a.end());
    double hi = (double)*max_element(a.begin(), a.end());
    vector<double> c(a.size());
    for (int round = 0; round < 60; ++round) {
        double x = (lo + hi) / 2;
        for (size_t i = 0; i < a.size(); ++i) c[i] = (double)a[i] - x;   // distance to the guess
        if (hasGoodBlock(c, L)) lo = x;
        else hi = x;
    }
    return lo;
}
// [endregion]
// [region median]
// largest possible lower median of a block with at least L values
ll bestMedian(const vector<ll>& a, int L) {
    vector<ll> values = a;
    sort(values.begin(), values.end());
    int lo = 0, hi = (int)values.size();              // values[lo] works, hi is a sure no
    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        int prefix = 0, before = 0, lowest = 0;
        bool ok = false;
        for (int i = 0; i < (int)a.size(); ++i) {
            prefix += a[i] >= values[mid] ? 1 : -1;
            if (i >= L) before += a[i - L] >= values[mid] ? 1 : -1, lowest = min(lowest, before);
            if (i + 1 >= L && prefix - lowest > 0) ok = true;   // more big values than small ones
        }
        if (ok) lo = mid;
        else hi = mid;
    }
    return values[lo];
}
// [endregion]
int main() {
    int n, L;
    cin >> n >> L;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << fixed << setprecision(7) << bestAverage(a, L) << " " << bestMedian(a, L) << "\n";
}
