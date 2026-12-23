#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// x = r_i (mod m_i) for all i: returns {x, lcm}, or {-1, -1} if the system is inconsistent
pair<ll, ll> solveCrt(const vector<pair<ll, ll>>& eq) {
    ll x = 0, m = 1;
    for (auto [r, n] : eq) {
        ll a = m, b = n, u = 1, v = 0;                  // extended Euclid: u * m = g (mod n)
        while (b) {
            ll q = a / b;
            a -= q * b, swap(a, b);
            u -= q * v, swap(u, v);
        }
        ll g = a, diff = (r - x % n + n) % n;
        if (diff % g) return {-1, -1};
        ll step = n / g;
        ll t = (ll)((__int128)(diff / g) * ((u % step + step) % step) % step);
        x += m * t, m *= step;
    }
    return {x, m};
}
// [endregion]
int main() {
    int k;
    cin >> k;
    vector<pair<ll, ll>> eq(k);
    for (auto& [r, m] : eq) cin >> r >> m;
    auto [x, m] = solveCrt(eq);
    cout << x << " " << m << "\n";
}
