#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> given(n), words;
    for (auto& w : given) std::cin >> w;
    std::sort(given.begin(), given.end(), [](const auto& a, const auto& b) { return a.size() > b.size(); });
    for (const auto& w : given) {                      // drop a word already inside a longer or equal one
        bool inside = false;
        for (const auto& kept : words) inside = inside || kept.find(w) != std::string::npos;
        if (!inside) words.push_back(w);
    }
    const int m = static_cast<int>(words.size());
    std::vector<std::vector<int>> added(m, std::vector<int>(m, 0));   // letters word b adds after word a
    for (int a = 0; a < m; ++a)
        for (int b = 0; b < m; ++b) {
            int overlap = static_cast<int>(std::min(words[a].size(), words[b].size()));
            while (overlap > 0 && words[a].compare(words[a].size() - overlap, overlap, words[b], 0, overlap) != 0) --overlap;
            added[a][b] = static_cast<int>(words[b].size()) - overlap;
        }
    std::vector<std::vector<int>> best(1 << m, std::vector<int>(m, 1000000));
    for (int i = 0; i < m; ++i) best[1 << i][i] = static_cast<int>(words[i].size());
    for (int used = 1; used < (1 << m); ++used)
        for (int last = 0; last < m; ++last) {
            if (!(used >> last & 1)) continue;
            for (int next = 0; next < m; ++next) {
                if (used >> next & 1) continue;
                int& slot = best[used | (1 << next)][next];
                slot = std::min(slot, best[used][last] + added[last][next]);
            }
        }
    std::cout << *std::min_element(best.back().begin(), best.back().end()) << '\n';
}
