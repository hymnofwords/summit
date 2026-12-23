// Brute force for "Sum of all stretch totals": adds up every stretch directly, O(n^2), exact in __int128.
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    __int128 total = 0;
    for (int l = 0; l < n; l++) {
        __int128 stretch = 0;
        for (int r = l; r < n; r++) {
            stretch += a[r];          // the total of a[l..r]
            total += stretch;
        }
    }
    const long long MOD = 1000000007;
    long long rem = (long long)(total % MOD);
    if (rem < 0) rem += MOD;
    std::cout << rem << '\n';
    return 0;
}
