#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// sum of floor((a i + b) / m) over 0 <= i < n, all arguments non-negative
ll floorSum(ll n, ll m, ll a, ll b) {
    ll total = 0;
    while (n) {
        if (a >= m) total += n * (n - 1) / 2 * (a / m), a %= m;
        if (b >= m) total += n * (b / m), b %= m;
        ll top = a * n + b;
        if (top < m) break;
        n = top / m, b = top % m;
        swap(m, a);
    }
    return total;
}
// lattice points with x >= 0, y >= 0 and a x + b y <= c
ll trianglePoints(ll a, ll b, ll c) {
    ll n = c / a + 1;                                    // x = 0 .. n - 1
    return floorSum(n, b, a, c - a * (n - 1)) + n;       // reversed x keeps the offset non-negative
}
// [endregion]
int main() {
    ll a, b, c;
    cin >> a >> b >> c;
    cout << trianglePoints(a, b, c) << "\n";
}
