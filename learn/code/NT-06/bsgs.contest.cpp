#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest x >= 0 with a^x = b (mod m), or -1; m need not be prime; m <= 1e9
ll discreteLog(ll a, ll b, ll m) {
    a %= m, b %= m;
    if (b == 1 % m) return 0;
    ll step = (ll)sqrtl((long double)m) + 1, e = 1, giant = 1, j = 1;
    unordered_map<ll, ll> baby;                                  // value b * a^j  ->  largest such j
    while (j <= step && (e = giant = e * a % m) != b) baby[e * b % m] = j++;
    if (e == b) return j;                                        // found while building the table
    if (gcd(m, e) != gcd(m, b)) return -1;                       // the two can never meet
    for (ll i = 2; i < step + 2; ++i) {
        e = e * giant % m;                                       // e = a^(step * i)
        auto it = baby.find(e);
        if (it != baby.end()) return step * i - it->second;
    }
    return -1;
}
// [endregion]
int main() {
    int q;
    cin >> q;
    while (q--) {
        ll a, b, m;
        cin >> a >> b >> m;
        cout << discreteLog(a, b, m) << "\n";
    }
}
