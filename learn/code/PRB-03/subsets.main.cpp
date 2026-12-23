#include <chrono>
#include <iostream>
#include "birthday.hpp"
int main() {
    int n;
    long long m;
    std::cin >> n >> m;
    std::vector<long long> a(n);
    for (long long& v : a) std::cin >> v;
    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    auto [x, y] = equal_subsets(a, m, 20000, rng);
    if (x == y) { std::cout << "NO\n"; return 0; }
    long long sx = 0, sy = 0;
    for (int i = 0; i < n; ++i) {
        if (x >> i & 1) sx = (sx + a[i]) % m;
        if (y >> i & 1) sy = (sy + a[i]) % m;
    }
    std::cout << (sx == sy ? "YES" : "WRONG PAIR") << '\n';  // the pair is checked before it is reported
}
