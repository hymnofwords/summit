#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll D;
    cin >> D;
    ll r = sqrtl((long double)D);
    if (r * r == D) { cout << "0 0\n"; return 0; }
    for (ll y = 1;; ++y) {
        ll v = D * y * y + 1, x = sqrtl((long double)v);
        if (x * x == v) { cout << x << " " << y << "\n"; break; }
    }
}
