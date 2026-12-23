#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using cd = complex<double>;
int main() {
    int faces, k, limit;
    cin >> faces >> k >> limit;
    vector<ll> d(limit + 1, 0);
    d[0] = 1;
    for (int i = 0; i < k; ++i) {
        vector<ll> e(limit + 1, 0);
        for (int s = 0; s <= limit; ++s)
            for (int f = 1; f <= faces && s + f <= limit; ++f) e[s + f] = (e[s + f] + d[s]) % 998244353;
        d = e;
    }
    for (ll x : d) cout << x << " ";
    cout << "\n";
}
