#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
// [region snippet]
// a * b mod m for any 64-bit values, three ways that must agree
u64 wide(u64 a, u64 b, u64 m) { return (u128)a * b % m; }
u64 doubling(u64 a, u64 b, u64 m) {                             // without a 128-bit type: needs m < 2^63
    u64 r = 0;
    for (a %= m, b %= m; b; b >>= 1) {
        if (b & 1) r = (r + a) % m;
        a = (a + a) % m;
    }
    return r;
}
// [endregion]
int main() {
    u64 a, b, m;
    cin >> a >> b >> m;
    cout << wide(a, b, m) << " " << doubling(a, b, m) << "\n";
}
