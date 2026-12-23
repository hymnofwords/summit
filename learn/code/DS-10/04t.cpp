#include <iostream>
#include "msort.hpp"
int main() {
    std::vector<int> a = {7, 2, 9, 4, 4, 1, 8, 3};
    MergeSortTree t(a);
    int total = 0;
    std::cout << "| Node used | Indices | Its sorted list | Values at most 4 |\n|---|---|---|---|\n";
    t.cover(1, 6, [&](int k) {
        int width = 1, first = k;
        while (first < t.size) { first *= 2; width *= 2; }
        int lo = first - t.size, c = 0;
        std::cout << "| " << k << " | " << lo;
        if (width > 1) std::cout << "–" << lo + width - 1;
        std::cout << " | ";
        for (int v : t.node[k]) { std::cout << v << ' '; c += v <= 4; }
        total += c;
        std::cout << "| " << c << " |\n";
    });
    std::cout << "| total | 1–6 | | " << total << " |\n";
}
