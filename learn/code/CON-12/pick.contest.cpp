#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// choose k different numbers from 1..n with sum s; empty result when impossible
vector<ll> choose(ll n, ll k, ll s) {
    if (s < k * (k + 1) / 2 || s > k * (2 * n - k + 1) / 2) return {};   // every value in between is reachable
    vector<ll> picked;
    ll limit = n;
    for (ll left = k; left > 0; --left) {
        ll rest = (left - 1) * left / 2;          // smallest possible sum of the others
        ll x = min(limit, s - rest);              // largest value that still leaves room
        picked.push_back(x);
        s -= x;
        limit = x - 1;
    }
    return picked;
}
// [endregion]
int main() {
    ll n, k, s;
    cin >> n >> k >> s;
    auto p = choose(n, k, s);
    if (p.empty()) cout << "NO";
    else {
        cout << "YES";
        for (ll x : p) cout << " " << x;
    }
    cout << "\n";
}
