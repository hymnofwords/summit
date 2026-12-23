#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> u(m), v(m);
    for (int i = 0; i < m; ++i) std::cin >> u[i] >> v[i];
    bool exists = false;
    for (int side = 0; side < (1 << n); ++side) {
        int across = 0;
        for (int i = 0; i < m; ++i) across += ((side >> u[i]) & 1) != ((side >> v[i]) & 1);
        exists = exists || 2 * across >= m;
    }
    std::cout << (exists ? "OK" : "BAD") << '\n';
}
