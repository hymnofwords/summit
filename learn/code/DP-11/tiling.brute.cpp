#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int h, w;
    cin >> h >> w;
    vector<string> g(h);
    for (string& row : g) cin >> row;                     // '.' free, '#' blocked
    vector<string> used = g;
    function<ll()> go = [&]() -> ll {
        for (int r = 0; r < h; ++r)
            for (int c = 0; c < w; ++c)
                if (used[r][c] == '.') {
                    ll total = 0;
                    used[r][c] = '#';
                    if (r + 1 < h && used[r + 1][c] == '.') used[r + 1][c] = '#', total += go(), used[r + 1][c] = '.';
                    if (c + 1 < w && used[r][c + 1] == '.') used[r][c + 1] = '#', total += go(), used[r][c + 1] = '.';
                    used[r][c] = '.';
                    return total;
                }
        return 1;
    };
    cout << go() << "\n";
}
