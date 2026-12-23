#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    unsigned long long s;
    std::cin >> n >> s;
    std::vector<unsigned long long> a(n);
    for (auto& x : a) std::cin >> x;
    unsigned long long best = 0;
    for (int m = 0; m < (1 << n); ++m) {
        unsigned long long v = s;
        for (int i = 0; i < n; ++i)
            if ((m >> i) & 1) v ^= a[i];
        best = std::max(best, v);
    }
    std::cout << best << '\n';
}
