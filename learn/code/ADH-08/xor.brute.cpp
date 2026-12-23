#include <array>
#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::array<int, 3>> c(m);
    for (auto& a : c) std::cin >> a[0] >> a[1] >> a[2];
    long long best = -1;
    for (long long code = 0; code < (1LL << (3 * n)); ++code) {
        auto x = [&](int v) { return static_cast<int>((code >> (3 * (v - 1))) & 7); };
        bool good = true;
        for (auto& a : c) good &= (x(a[0]) ^ x(a[1])) == a[2];
        if (!good) continue;
        long long s = 0;
        for (int v = 1; v <= n; ++v) s += x(v);
        if (best < 0 || s < best) best = s;
    }
    std::cout << best << '\n';
}
