#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// heaviest set of numbers that is linearly independent under XOR: greedy by weight
ll heaviestBasis(vector<pair<ll, ll>> items) {          // {weight, value}
    sort(items.rbegin(), items.rend());
    vector<ll> basis(62, 0);
    ll total = 0;
    for (auto [w, x] : items) {
        for (int b = 61; b >= 0 && x; --b) {
            if (!(x >> b & 1)) continue;
            if (!basis[b]) { basis[b] = x, total += w; break; }
            x ^= basis[b];
        }
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> a(n);
    for (auto& [w, x] : a) cin >> w >> x;
    cout << heaviestBasis(a) << "\n";
}
