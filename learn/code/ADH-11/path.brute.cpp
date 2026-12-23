#include <iostream>
#include <string>
#include <vector>
// Searches for any winning line-up; one always exists.
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> win(n);
    for (auto& row : win) std::cin >> row;
    std::vector<std::vector<bool>> can(1 << n, std::vector<bool>(n, false));
    for (int v = 0; v < n; ++v) can[1 << v][v] = true;
    for (int mask = 1; mask < (1 << n); ++mask)
        for (int v = 0; v < n; ++v)
            if (can[mask][v])
                for (int w = 0; w < n; ++w)
                    if (!(mask >> w & 1) && win[v][w] == '1') can[mask | 1 << w][w] = true;
    bool found = false;
    for (int v = 0; v < n; ++v) found = found || can[(1 << n) - 1][v];
    std::cout << (found ? "OK\n" : "NONE\n");
}
