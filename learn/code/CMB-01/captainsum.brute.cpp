// Second check for "Teams with a captain" on larger n: adds k * C(n, k) (or k(k-1) * C(n, k)) over all
// team sizes k, with factorial tables modulo 10^9 + 7. A different route to the same count. n <= 2 * 10^5.
#include <iostream>
#include <vector>

const long long MOD = 1000000007;
long long pw(long long b, long long e) { long long r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }

int main() {
    const int N = 200000;
    std::vector<long long> f(N + 1, 1), inv(N + 1, 1);
    for (int i = 1; i <= N; i++) f[i] = f[i - 1] * i % MOD;
    inv[N] = pw(f[N], MOD - 2);
    for (int i = N; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
    int t;
    std::cin >> t;
    while (t--) {
        long long n;
        int c;
        std::cin >> n >> c;
        long long sum = 0;
        for (long long k = 1; k <= n; k++) {
            long long ways = f[n] * inv[k] % MOD * inv[n - k] % MOD;     // teams of size k
            long long roles = c == 1 ? k : k * (k - 1) % MOD;              // captain (and vice) inside the team
            sum = (sum + ways * roles) % MOD;
        }
        std::cout << sum << '\n';
    }
    return 0;
}
