#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// sum of a_i xor a_j over all pairs i < j, counted one bit at a time
ll pairXorSum(const vector<ll>& a) {
    ll n = a.size(), total = 0;
    for (int b = 0; b < 30; ++b) {
        ll ones = 0;
        for (ll x : a) ones += x >> b & 1;
        total += ones * (n - ones) << b;       // pairs that differ at bit b
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cout << pairXorSum(a) << "\n";
}
