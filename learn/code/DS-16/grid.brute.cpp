#include <iostream>
#include <string>
#include <vector>
int main() {
    int R, C, h, w;
    std::cin >> R >> C >> h >> w;
    std::vector<std::string> g(R), s(h);
    for (auto& x : g) std::cin >> x;
    for (auto& x : s) std::cin >> x;
    long long fits = 0, squares = 0;
    for (int r = 0; r + h <= R; ++r)
        for (int c = 0; c + w <= C; ++c) {
            bool ok = true;
            for (int i = 0; i < h; ++i)
                for (int j = 0; j < w; ++j)
                    if (s[i][j] != '?' && s[i][j] != g[r + i][c + j]) ok = false;
            fits += ok;
        }
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            for (int d = 1; r + d < R && c + d < C; ++d)
                squares += g[r][c] == '#' && g[r + d][c] == '#' && g[r][c + d] == '#' && g[r + d][c + d] == '#';
    std::cout << fits << ' ' << squares << '\n';
}
