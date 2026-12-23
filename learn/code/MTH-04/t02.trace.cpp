#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<std::pair<int, int>> e{{1, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {4, 6}, {5, 6}, {3, 5}};
    std::vector<bool> gone(7, false);
    int answer = 0;
    std::cout << "| Step | Friends left (1..6) | Removed | Its count | Largest so far |\n|---|---|---|---|---|\n";
    for (int step = 1; step <= 6; ++step) {
        std::vector<int> d(7, 0);
        for (auto [u, v] : e)
            if (!gone[u] && !gone[v]) ++d[u], ++d[v];
        int pick = 0;
        for (int v = 1; v <= 6; ++v)
            if (!gone[v] && (!pick || d[v] < d[pick])) pick = v;
        answer = std::max(answer, d[pick]);
        std::cout << "| " << step << " | ";
        for (int v = 1; v <= 6; ++v) std::cout << (v > 1 ? " " : "") << (gone[v] ? std::string("-") : std::to_string(d[v]));
        std::cout << " | " << pick << " | " << d[pick] << " | " << answer << " |\n";
        gone[pick] = true;
    }
}
