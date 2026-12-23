// Add the edges one at a time and watch V - E + F - C.
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    int n = 0, m = 0;
    std::cin >> n >> m;
    std::vector<int> group(n);
    std::iota(group.begin(), group.end(), 0);
    int pieces = n, edges = 0, regions = 1;
    std::cout << "| edge added | what it does | V | E | F | C | V - E + F - C |\n|---|---|---:|---:|---:|---:|---:|\n";
    auto row = [&](const std::string& edge, const char* what) {
        std::cout << "| " << edge << " | " << what << " | " << n << " | " << edges << " | " << regions << " | " << pieces
                  << " | " << n - edges + regions - pieces << " |\n";
    };
    row("none", "dots on a blank page");
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        std::cin >> u >> v;
        ++edges;
        int a = group[u - 1], b = group[v - 1];
        if (a != b) {
            for (int& g : group)
                if (g == a) g = b;
            --pieces;
            row(std::to_string(u) + "-" + std::to_string(v), "joins two pieces");
        } else {
            ++regions;
            row(std::to_string(u) + "-" + std::to_string(v), "closes a loop");
        }
    }
}
