// Backtracking: always cover the first empty cell, trying both orientations.
#include <iostream>
#include <vector>
int m, n, a, b;
std::vector<int> used;
bool fill(int from) {
    while (from < m * n && used[from]) ++from;
    if (from == m * n) return true;
    int r = from / n, c = from % n;
    for (auto [h, w] : {std::pair{a, b}, std::pair{b, a}}) {
        if (r + h > m || c + w > n) continue;
        bool free = true;
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) free = free && !used[(r + i) * n + c + j];
        if (!free) continue;
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) used[(r + i) * n + c + j] = 1;
        bool ok = fill(from);
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j) used[(r + i) * n + c + j] = 0;
        if (ok) return true;
    }
    return false;
}
int main() {
    std::cin >> m >> n >> a >> b;
    used.assign(static_cast<std::size_t>(m * n), 0);
    std::cout << (m * n % (a * b) == 0 && fill(0) ? "YES" : "NO") << '\n';
}
