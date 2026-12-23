#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main() {
    ll a, b, c, r = 0;
    cin >> a >> b >> c;
    for (ll x = 0; a * x <= c; ++x)
        for (ll y = 0; a * x + b * y <= c; ++y) ++r;
    cout << r << "\n";
}
