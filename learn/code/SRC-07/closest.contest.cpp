// Closest load, contest version: sorted lists of sums are built by merging, so no sort is needed, and the two lists are swept together.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region snippet]
vector<ll> sortedSums(const vector<ll>& a) {
    vector<ll> sums = {0};
    for (ll x : a) {
        vector<ll> shifted(sums.size()), merged(2 * sums.size());
        for (size_t i = 0; i < sums.size(); ++i) shifted[i] = sums[i] + x;         // still sorted
        merge(sums.begin(), sums.end(), shifted.begin(), shifted.end(), merged.begin());
        sums.swap(merged);
    }
    return sums;
}
// [endregion]

int main() {
    int n;
    ll T;
    scanf("%d %lld", &n, &T);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    vector<ll> L = sortedSums(vector<ll>(a.begin(), a.begin() + n / 2)), R = sortedSums(vector<ll>(a.begin() + n / 2, a.end()));
    ll best = llabs(T);
    // Walk L upwards and R downwards: for each l the best partner is the r nearest to T - l.
    int j = (int)R.size() - 1;
    for (size_t i = 0; i < L.size(); ++i) {
        while (j > 0 && L[i] + R[j] > T) --j;                         // R[j] is the largest sum that keeps l + r <= T (if any)
        best = min(best, llabs(L[i] + R[j] - T));
        if (j + 1 < (int)R.size()) best = min(best, llabs(L[i] + R[j + 1] - T));
    }
    printf("%lld\n", best);
}
