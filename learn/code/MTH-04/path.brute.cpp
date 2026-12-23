#include <iostream>
#include <string>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> b(n);
    for (auto& r : b) std::cin >> r;
    std::vector<std::vector<char>> can(1 << n, std::vector<char>(n, 0));
    for (int v = 0; v < n; ++v) can[1 << v][v] = 1;
    bool any = false;
    for (int s = 1; s < (1 << n); ++s)
        for (int v = 0; v < n; ++v) {
            if (!can[s][v]) continue;
            any = any || s == (1 << n) - 1;
            for (int u = 0; u < n; ++u)
                if (!(s >> u & 1) && b[v][u] == '1') can[s | 1 << u][u] = 1;
        }
    std::cout << (any ? "OK" : "BAD") << '\n';
}
