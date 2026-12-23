#include <iostream>
#include <string>
#include <utility>
#include <vector>
// Tries every set of switches.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [a, b] : edges) std::cin >> a >> b;
    std::string s;
    std::cin >> s;
    long long ways = 0;
    for (long long mask = 0; mask < (1LL << m); ++mask) {
        std::string t = s;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) t[edges[i].first - 1] ^= 1, t[edges[i].second - 1] ^= 1;
        ways += t == std::string(n, '0');
    }
    if (ways) std::cout << "YES " << ways << '\n';
    else std::cout << "NO\n";
}
