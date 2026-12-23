#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (long long& x : a) std::cin >> x;
    long long total = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        long long lo = 1'000'000'000, hi = -1'000'000'000;
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) {
                lo = std::min(lo, a[i]);
                hi = std::max(hi, a[i]);
            }
        total += hi - lo;
    }
    std::cout << total % 1'000'000'007 << '\n';
}
