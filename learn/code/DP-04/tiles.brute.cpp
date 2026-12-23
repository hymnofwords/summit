#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (auto& row : g) cin >> row;
    function<long long()> go = [&]() -> long long {
        for (int r = 0; r < h; ++r)
            for (int c = 0; c < w; ++c) {
                if (g[r][c] != '.') continue;
                long long s = 0;
                if (c + 1 < w && g[r][c + 1] == '.') g[r][c] = g[r][c + 1] = 'x', s += go(), g[r][c] = g[r][c + 1] = '.';
                if (r + 1 < h && g[r + 1][c] == '.') g[r][c] = g[r + 1][c] = 'x', s += go(), g[r][c] = g[r + 1][c] = '.';
                return s;                          // the first empty cell must be covered
            }
        return 1;
    };
    cout << go() % 1000000007 << "\n";
}
