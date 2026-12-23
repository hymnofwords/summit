#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region sums]
// how many pairs (i, j) have a[i] + b[j] <= x?  both lists are sorted
ll sumsAtMost(const vector<ll>& a, const vector<ll>& b, ll x) {
    ll count = 0;
    int j = (int)b.size();
    for (ll v : a) {                                  // v grows, so the finger j only moves left
        while (j > 0 && v + b[j - 1] > x) --j;
        count += j;
    }
    return count;
}
ll kthSum(vector<ll> a, vector<ll> b, ll k) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    ll lo = a.front() + b.front() - 1, hi = a.back() + b.back();   // lo is a sure no, hi a sure yes
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (sumsAtMost(a, b, mid) >= k) hi = mid;
        else lo = mid;
    }
    return hi;
}
// [endregion]
// [region products]
ll floorDiv(ll p, ll q) { return p / q - ((p % q != 0) && ((p < 0) != (q < 0))); }
ll ceilDiv(ll p, ll q) { return -floorDiv(-p, q); }
// how many pairs have a[i] * b[j] <= x?  b is sorted, signs may be mixed
ll productsAtMost(const vector<ll>& a, const vector<ll>& b, ll x) {
    ll count = 0;
    for (ll v : a) {
        if (v > 0) count += upper_bound(b.begin(), b.end(), floorDiv(x, v)) - b.begin();
        else if (v < 0) count += b.end() - lower_bound(b.begin(), b.end(), ceilDiv(x, v));
        else if (x >= 0) count += (ll)b.size();
    }
    return count;
}
ll kthProduct(const vector<ll>& a, vector<ll> b, ll k) {
    sort(b.begin(), b.end());
    ll lo = -(ll)1e18 - 1, hi = (ll)1e18;             // |a|, |b| <= 10^9
    while (hi - lo > 1) {
        ll mid = lo + (hi - lo) / 2;
        if (productsAtMost(a, b, mid) >= k) hi = mid;
        else lo = mid;
    }
    return hi;
}
// [endregion]
int main() {
    int n, m;
    ll k;
    cin >> n >> m >> k;
    vector<ll> a(n), b(m);
    for (ll& x : a) cin >> x;
    for (ll& x : b) cin >> x;
    cout << kthSum(a, b, k) << " " << kthProduct(a, b, k) << "\n";
}
