#include <iostream>
#include <vector>
int main() {
    std::vector<int> c{0, 0, 5, 0, 0};
    std::cout << "| Moves made | Cells -2..2 | Sum of position squared |\n|---|---|---|\n";
    for (int moves = 0;; ++moves) {
        int squares = 0;
        for (int i = 0; i < 5; ++i) squares += (i - 2) * (i - 2) * c[i];
        std::cout << "| " << moves << " | `";
        for (int i = 0; i < 5; ++i) std::cout << (i ? " " : "") << c[i];
        std::cout << "` | " << squares << " |\n";
        int i = 1;
        while (i < 4 && c[i] < 2) ++i;
        if (i == 4) break;
        c[i] -= 2, ++c[i - 1], ++c[i + 1];
    }
}
