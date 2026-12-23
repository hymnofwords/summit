// Second check for "Playlist shuffles" on large n, by a different formula without any inverse:
// (n-k)! * (n-k+1)(n-k)...(n-2k+2), the fast songs' order times an ordered placement of the slow songs into gaps.
#include <iostream>

int main() {
    const long long MOD = 1000000007;
    int t;
    std::cin >> t;
    while (t--) {
        long long n, k;
        std::cin >> n >> k;
        long long fast = n - k, ans = 1;
        for (long long i = 2; i <= fast; i++) ans = ans * i % MOD;
        if (k > fast + 1) ans = 0;
        for (long long i = 0; i < k && ans != 0; i++) ans = ans * ((fast + 1 - i) % MOD) % MOD;
        std::cout << ans << '\n';
    }
    return 0;
}
