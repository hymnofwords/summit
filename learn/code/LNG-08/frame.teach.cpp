// LNG-08.05 Example 2 (teaching): hollow H x W box printed with 0-based border checks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region frame]
    int H, W;
    cin >> H >> W;
    for (int r = 0; r < H; r++) {                  // H rows: 0 .. H - 1
        for (int c = 0; c < W; c++) {              // W columns: 0 .. W - 1
            bool onBorder = (r == 0 || r == H - 1 || c == 0 || c == W - 1);
            cout << (onBorder ? '#' : '.');
        }
        cout << "\n";
    }
    // [endregion]
}
