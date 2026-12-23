#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ll n;
    int k;
    cin >> n >> k;
    ll total = 0, inner = 0;
    for (ll i = 1; i <= n; ++i) {
        ll p = 1;
        for (int j = 0; j < k; ++j) p = p * i % 1000000007;
        inner = (inner + p) % 1000000007;
        total = (total + inner) % 1000000007;
    }
    cout << total << "\n";
}
