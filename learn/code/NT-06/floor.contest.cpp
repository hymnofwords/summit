#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// sum over i = 0 .. n-1 of floor((a*i + b) / m), for n, a, b >= 0 and m >= 1
ll floorSum(ll n, ll m, ll a, ll b) {
    ll total = 0;
    while (n > 0) {
        if (a >= m) total += (n - 1) * n / 2 * (a / m), a %= m;  // whole multiples of the slope
        if (b >= m) total += n * (b / m), b %= m;                // whole multiples of the offset
        ll top = a * n + b;
        if (top < m) break;                                      // every remaining term is 0
        n = top / m, b = top % m;                                // count the lattice points sideways
        swap(m, a);
    }
    return total;
}
// [endregion]
int main() {
    int q;
    cin >> q;
    while (q--) {
        ll n, m, a, b;
        cin >> n >> m >> a >> b;
        cout << floorSum(n, m, a, b) << "\n";
    }
}
