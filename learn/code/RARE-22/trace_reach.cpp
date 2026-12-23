// Six vertices, bands of three targets (the real code uses bands of 64 or more).
#include <iostream>
#include <string>
#include <vector>
int main() {
    int n, u, v;
    std::cin >> n;
    std::vector<std::vector<int>> next(n + 1);
    while (std::cin >> u >> v) next[u].push_back(v);
    const int band = 3;
    std::vector<int> total(n + 1, 0);
    std::cout << "| Phase | Targets | Row of 1 | Row of 2 | Row of 3 | Row of 4 | Row of 5 | Row of 6 |\n|---|---|---|---|---|---|---|---|\n";
    for (int low = 1, phase = 1; low <= n; low += band, ++phase) {
        std::vector<std::vector<bool>> row(n + 1, std::vector<bool>(band, false));
        for (int a = n; a >= 1; --a) {
            if (a >= low && a < low + band) row[a][a - low] = true;
            for (int b : next[a])
                for (int i = 0; i < band; ++i) row[a][i] = row[a][i] || row[b][i];
        }
        std::cout << "| " << phase << " | " << low << " to " << low + band - 1;
        for (int a = 1; a <= n; ++a) {
            std::string s;
            for (int i = 0; i < band; ++i) s += row[a][i] ? '1' : '0', total[a] += row[a][i];
            std::cout << " | `" << s << "`";
        }
        std::cout << " |\n";
    }
    std::cout << "| sum of ones | all";
    for (int a = 1; a <= n; ++a) std::cout << " | " << total[a];
    std::cout << " |\n";
}
