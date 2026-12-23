#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i] >> b[i];
    int best = 1'000'000'000;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int x = 0, y = 0;
        for (int i = 0; i < n; ++i) { if (mask >> i & 1) x += a[i]; else y += b[i]; }
        best = std::min(best, std::max(x, y));
    }
    std::cout << best << '\n';
}
