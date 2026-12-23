#include <array>
#include <iostream>
#include <vector>
int main() {
    int n, m, bits;
    std::cin >> n >> m >> bits;
    std::vector<std::array<int, 3>> c(m);
    for (auto& a : c) std::cin >> a[0] >> a[1] >> a[2];
    std::vector<int> best;
    int bestSum = -1;
    for (int code = 0; code < (1 << (bits * n)); ++code) {
        std::vector<int> x(n);
        int s = 0;
        for (int v = 0; v < n; ++v) s += x[v] = (code >> (bits * v)) & ((1 << bits) - 1);
        bool good = true;
        for (auto& a : c) good &= (x[a[0] - 1] | x[a[1] - 1]) == a[2];
        if (good && s > bestSum) { bestSum = s; best = x; }
    }
    if (bestSum < 0) { std::cout << "NO\n"; return 0; }
    std::cout << "YES";
    for (int v : best) std::cout << ' ' << v;
    std::cout << '\n';
}
