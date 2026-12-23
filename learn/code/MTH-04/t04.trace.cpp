#include <iostream>
int main() {
    std::cout << "| Board | Colour 0 | Colour 1 | Colour 2 | Colour 3 |\n|---|---|---|---|---|\n";
    for (auto [m, n] : {std::pair{4, 6}, std::pair{6, 6}, std::pair{5, 8}, std::pair{10, 10}}) {
        int c[4] = {};
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) ++c[(i + j) % 4];
        std::cout << "| " << m << " by " << n << " | " << c[0] << " | " << c[1] << " | " << c[2] << " | " << c[3] << " |\n";
    }
}
