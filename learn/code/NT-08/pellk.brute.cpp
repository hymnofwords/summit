#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll D, k, M, x1 = 0, y1 = 0;
    cin >> D >> k >> M;
    for (ll y = 1; !y1; ++y) {
        ll v = D * y * y + 1, x = sqrtl((long double)v);
        if (x * x == v) x1 = x, y1 = y;
    }
    ll x = 1, y = 0;
    for (ll i = 0; i < k; ++i) {
        ll nx = (x * (x1 % M) + D % M * y % M * (y1 % M)) % M;
        y = (x * (y1 % M) + y * (x1 % M)) % M, x = nx;
    }
    cout << x % M << " " << y << "\n";
}
