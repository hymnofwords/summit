#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// smallest x >= 0 with a^x = b (mod m), or -1; a and m need not be coprime
ll discreteLog(ll a, ll b, ll m) {
    a %= m, b %= m;
    ll k = 1 % m, add = 0, g;
    while ((g = gcd(a, m)) > 1) {                       // peel common factors off the modulus
        if (b == k) return add;
        if (b % g) return -1;
        b /= g, m /= g, ++add;
        k = k * (a / g) % m;
    }
    ll n = (ll)sqrtl((long double)m) + 1;               // baby-step giant-step on k * a^x = b
    unordered_map<ll, ll> baby;
    ll cur = b, step = 1;
    for (ll q = 0; q <= n; ++q) baby[cur] = q, cur = cur * a % m;
    for (ll i = 0; i < n; ++i) step = step * a % m;
    cur = k;
    for (ll p = 1; p <= n; ++p) {
        cur = cur * step % m;
        auto it = baby.find(cur);
        if (it != baby.end()) return n * p - it->second + add;
    }
    return -1;
}
// [endregion]
int main() {
    ll a, b, m;
    cin >> a >> b >> m;
    cout << discreteLog(a, b, m) << "\n";
}
