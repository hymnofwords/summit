#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll n, total = 0;
    int limit;
    cin >> n >> limit;
    for (ll k = 1; k <= n; ++k) {
        ll m = k, phi = k;
        for (ll p = 2; p * p <= m; ++p)
            if (m % p == 0) {
                while (m % p == 0) m /= p;
                phi -= phi / p;
            }
        if (m > 1) phi -= phi / m;
        total += phi;
    }
    cout << total << "\n";
}
