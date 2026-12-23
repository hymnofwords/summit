#include <algorithm>
#include <iostream>
#include "prufer.hpp"
// Input: n, then n-2 labels in 1..n. Output: sorted edges, then the code read back from them.
int main() {
    int n;
    std::cin >> n;
    std::vector<int> code(n - 2);
    for (int& v : code) {
        std::cin >> v;
        --v;
    }
    Edges edges = decode(code), sorted = edges;
    for (auto& [u, v] : sorted)
        if (u > v) std::swap(u, v);
    std::sort(sorted.begin(), sorted.end());
    for (auto [u, v] : sorted) std::cout << u + 1 << '-' << v + 1 << ' ';
    std::cout << '\n';
    for (int v : encode(n, edges)) std::cout << v + 1 << ' ';
    std::cout << '\n';
}
