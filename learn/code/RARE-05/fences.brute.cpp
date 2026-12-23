// Paint the fences on a grid twice as fine and flood the empty squares.
#include <iostream>
#include <vector>

int main() {
    int s = 0;
    std::cin >> s;
    const int N = 40;
    std::vector<std::vector<int>> used(N, std::vector<int>(N, 0));
    for (int i = 0; i < s; ++i) {
        int x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        int dx = (x2 > x1) - (x2 < x1), dy = (y2 > y1) - (y2 < y1);
        for (int x = 2 * x1 + 2, y = 2 * y1 + 2;; x += dx, y += dy) {
            used[x][y] = 1;
            if (x == 2 * x2 + 2 && y == 2 * y2 + 2) break;
        }
    }
    int regions = 0;
    for (int x = 0; x < N; ++x)
        for (int y = 0; y < N; ++y) {
            if (used[x][y]) continue;
            ++regions;
            std::vector<std::pair<int, int>> todo{{x, y}};
            used[x][y] = 1;
            while (!todo.empty()) {
                auto [a, b] = todo.back();
                todo.pop_back();
                const int step[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
                for (auto& d : step) {
                    int c = a + d[0], e = b + d[1];
                    if (c >= 0 && c < N && e >= 0 && e < N && !used[c][e]) used[c][e] = 1, todo.push_back({c, e});
                }
            }
        }
    std::cout << regions - 1 << '\n';  // one of them is the outside
}
