#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll a, b, c, d;
    cin >> a >> b >> c >> d;
    for (ll q = 1;; ++q) {
        ll p = a * q / b + 1;
        if (p * d < c * q) { cout << p << " " << q << "\n"; break; }
    }
}
