#include <iostream>
#include <string>
#include "grid.hpp"
int main() {
    int g[4][4] = {{9, 4, 7, 6}, {8, 5, 3, 9}, {6, 2, 8, 7}, {7, 6, 5, 1}};
    MinGrid t(4, 4);
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) t.set(r, c, g[r][c]);
    auto span = [](int k) {
        int width = 1, first = k;
        while (first < 4) { first *= 2; width *= 2; }
        int lo = first - 4;
        return width == 1 ? std::to_string(lo) : std::to_string(lo) + "–" + std::to_string(lo + width - 1);
    };
    int best = INT_MAX;
    std::cout << "| Row node | Rows | Column node | Columns | Stored minimum |\n|---|---|---|---|---|\n";
    auto row = [&](int i) {
        for (int a = 1 + 4, b = 3 + 4; a < b; a /= 2, b /= 2) {   // columns 1..2
            auto say = [&](int j) {
                std::cout << "| " << i << " | " << span(i) << " | " << j << " | " << span(j) << " | " << t.t[i][j] << " |\n";
                best = std::min(best, t.t[i][j]);
            };
            if (a % 2 == 1) say(a++);
            if (b % 2 == 1) say(--b);
        }
    };
    for (int a = 1 + 4, b = 3 + 1 + 4; a < b; a /= 2, b /= 2) {   // rows 1..3
        if (a % 2 == 1) row(a++);
        if (b % 2 == 1) row(--b);
    }
    std::cout << "| all | 1–3 | | 1–2 | " << best << " |\n";
}
