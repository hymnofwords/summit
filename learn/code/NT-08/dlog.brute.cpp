#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll a, b, m;
    cin >> a >> b >> m;
    ll cur = 1 % m;
    for (ll x = 0; x <= 2 * m + 5; ++x) {
        if (cur == b % m) { cout << x << "\n"; return 0; }
        cur = cur * a % m;
    }
    cout << -1 << "\n";
}
