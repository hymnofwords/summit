#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// split the array into at most k contiguous blocks so that the largest block sum is smallest
ll smallestLargest(const vector<ll>& a, int k) {
    ll lo = *max_element(a.begin(), a.end()), hi = accumulate(a.begin(), a.end(), 0LL);
    while (lo < hi) {
        ll limit = (lo + hi) / 2, sum = 0;
        int blocks = 1;
        for (ll x : a) {
            if (sum + x > limit) ++blocks, sum = 0;       // greedy: extend the block as long as it fits
            sum += x;
        }
        if (blocks <= k) hi = limit;
        else lo = limit + 1;
    }
    return lo;
}
// [endregion]
int main() {
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << smallestLargest(a, k) << "\n";
}
