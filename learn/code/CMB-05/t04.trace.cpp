#include <cstdio>
#include "prufer.hpp"
int main() {
    std::vector<int> code{5, 3, 5, 2, 3};     // labels 1..7
    std::vector<int> zero;
    for (int v : code) zero.push_back(v - 1);
    Edges edges = decode(zero);
    std::vector<int> degree(7, 1);
    for (int v : zero) ++degree[v];
    std::printf("| Step | Degrees of 1..7 before | Smallest leaf | Next code label | Edge added |\n|---:|---|---:|---:|---|\n");
    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto [u, v] = edges[i];
        std::printf("| %zu | ", i + 1);
        for (int d : degree) std::printf("%d ", d);
        if (i < zero.size())
            std::printf("| %d | %d | %d-%d |\n", u + 1, v + 1, u + 1, v + 1);
        else
            std::printf("| %d | (code used up) | %d-%d |\n", u + 1, u + 1, v + 1);
        --degree[u];
        --degree[v];
    }
    std::printf("\nEncoding these six edges again gives");
    for (int v : encode(7, edges)) std::printf(" %d", v + 1);
    std::printf(".\n");
}
