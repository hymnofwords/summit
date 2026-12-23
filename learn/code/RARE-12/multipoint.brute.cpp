#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
const ll MOD = 998244353;
int main() {
    int n, m;
    cin >> n >> m;
    Poly f(n);
    for (ll& x : f) cin >> x;
    while (m--) {
        ll x, value = 0, p = 1;
        cin >> x;
        for (ll c : f) value = (value + c * p) % MOD, p = p * x % MOD;
        cout << value << " ";
    }
    cout << "\n";
}
