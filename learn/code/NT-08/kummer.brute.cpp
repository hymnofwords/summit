#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll n, k, p;
    cin >> n >> k >> p;
    auto count = [&](ll m) {
        ll v = 0;
        for (ll i = 2; i <= m; ++i)
            for (ll x = i; x % p == 0; x /= p) ++v;
        return v;
    };
    cout << count(n) - count(k) - count(n - k) << "\n";
}
