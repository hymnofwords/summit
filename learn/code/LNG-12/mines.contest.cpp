#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> g(H + 2, string(W + 2, '.'));
    for (int r = 1; r <= H; ++r) {
        string row;
        cin >> row;
        for (int c = 1; c <= W; ++c) g[r][c] = row[c - 1];
    }
    for (int r = 1; r <= H; ++r) {
        for (int c = 1; c <= W; ++c) {
            if (g[r][c] == '#') {
                cout << '#';
            } else {
                int cnt = 0;
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc)
                        if (g[r + dr][c + dc] == '#') ++cnt;
                cout << cnt;
            }
        }
        cout << '\n';
    }
    return 0;
}
