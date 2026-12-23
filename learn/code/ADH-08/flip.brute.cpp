// Try every choice of rows and columns to flip; report whether one of them works.
#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<long long>> a(n, std::vector<long long>(m));
    for (auto& row : a)
        for (auto& x : row) std::cin >> x;
    for (int mask = 0; mask < (1 << (n + m)); ++mask) {
        bool good = true;
        for (int i = 0; i < n + m && good; ++i) {
            long long s = 0;
            for (int j = 0; j < (i < n ? m : n); ++j) {
                int r = i < n ? i : j, c = i < n ? j : i - n;
                bool neg = ((mask >> r) & 1) ^ ((mask >> (n + c)) & 1);
                s += neg ? -a[r][c] : a[r][c];
            }
            good = s >= 0;
        }
        if (good) { std::cout << "OK\n"; return 0; }
    }
    std::cout << "NONE\n";
}
