#include <iostream>
#include "grid.hpp"
// Count triples (corner, corner + d to the right, corner + d below) that are all black, d >= 1.
int main() {
    int R, C;
    std::cin >> R >> C;
    std::vector<std::string> g(R);
    for (auto& s : g) std::cin >> s;
    std::vector<Row> row = pack(g);
    long long total = 0;
    for (int a = 0; a < R; ++a)
        for (int b = a + 1; b < R; ++b)
            total += static_cast<long long>((row[a] & row[b] & (row[a] >> (b - a))).count());
    std::cout << total << '\n';
}
