#include <cstdio>
#include <string>
#include "path.hpp"
// Five players with cycles among their results.
int main() {
    const char* win[5] = {"01010", "00101", "10010", "01001", "10100"};
    std::vector<int> line;
    int asked = 0;
    std::printf("Wins: 1 over 2 and 4; 2 over 3 and 5; 3 over 1 and 4; 4 over 2 and 5; 5 over 1 and 3.\n\n");
    std::printf("| Newcomer | Questions asked (answer) | Line afterwards |\n|---:|---|---|\n");
    for (int x = 0; x < 5; ++x) {
        std::string log;
        int lo = 0, hi = static_cast<int>(line.size());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            bool w = win[line[mid]][x] == '1';
            ++asked;
            if (!log.empty()) log += "; ";
            log += std::to_string(line[mid] + 1) + " beats " + std::to_string(x + 1) + "? " + (w ? "yes" : "no");
            if (w) lo = mid + 1;
            else hi = mid;
        }
        line.insert(line.begin() + lo, x);
        std::string s;
        for (int v : line) s += (s.empty() ? "" : " > ") + std::to_string(v + 1);
        std::printf("| %d | %s | %s |\n", x + 1, log.empty() ? "none" : log.c_str(), s.c_str());
    }
    std::printf("\n%d questions in all.\n", asked);
    auto same = lineUp(5, [&](int a, int b) { return win[a][b] == '1'; });
    if (same != line) return 1;
}
