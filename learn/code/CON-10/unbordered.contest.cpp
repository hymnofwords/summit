#include <iostream>
#include <vector>

using ll = long long;
const ll MOD = 998244353;

// [region contest]
// u[len] = number of unbordered strings of length len over k letters, mod MOD. O(n).
std::vector<ll> unbordered(ll k, int n) {
    std::vector<ll> u(n + 1, 0);
    for (int len = 1; len <= n; ++len) {
        if (len == 1) u[len] = k % MOD;
        else {
            u[len] = k % MOD * u[len - 1] % MOD;
            if (len % 2 == 0) u[len] = (u[len] - u[len / 2] + MOD) % MOD;
        }
    }
    return u;
}
// [endregion]

int main() {
    ll k;
    int n;
    std::cin >> k >> n;
    const std::vector<ll> u = unbordered(k, n);
    for (int len = 1; len <= n; ++len) std::cout << u[len] << (len == n ? '\n' : ' ');
}
