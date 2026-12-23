#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll n, k, p;
    int e;
    cin >> n >> k >> p >> e;
    ll q = 1;
    for (int i = 0; i < e; ++i) q *= p;
    vector<ll> row(n + 1, 0);
    row[0] = 1 % q;
    for (ll i = 1; i <= n; ++i)
        for (ll j = i; j; --j) row[j] = (row[j] + row[j - 1]) % q;
    cout << (k <= n ? row[k] : 0) << "\n";
}
