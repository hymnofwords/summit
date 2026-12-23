#include <iostream>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> u(m), v(m);
    for (int i = 0; i < m; ++i) std::cin >> u[i] >> v[i];
    int best = m;
    for (int side = 1; side < (1 << n) - 1; ++side) {
        int across = 0;
        for (int i = 0; i < m; ++i) across += ((side >> u[i]) & 1) != ((side >> v[i]) & 1);
        if (across < best) best = across;
    }
    std::cout << best << '\n';
}
