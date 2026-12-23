// Brute force for modcomb: Pascal's triangle modulo 10^9 + 7, additions only (n <= 2000).
#include <iostream>
#include <vector>

int main() {
    const long long MOD = 1000000007;
    const int N = 2000;
    std::vector<std::vector<long long>> c(N + 1, std::vector<long long>(N + 1, 0));
    for (int n = 0; n <= N; n++) {
        c[n][0] = 1;
        for (int k = 1; k <= n; k++) c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % MOD;
    }
    int q;
    std::cin >> q;
    while (q--) {
        int n, k;
        std::cin >> n >> k;
        std::cout << ((k < 0 || k > n) ? 0 : c[n][k]) << '\n';
    }
    return 0;
}
