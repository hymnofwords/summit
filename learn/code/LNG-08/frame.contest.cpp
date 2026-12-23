// LNG-08.05 Example 2 (contest): compact loop using 1-based border indices.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region frame]
    int H, W;
    cin >> H >> W;
    for (int r = 1; r <= H; r++) {
        for (int c = 1; c <= W; c++)
            cout << (r == 1 || r == H || c == 1 || c == W ? '#' : '.');
        cout << "\n";
    }
    // [endregion]
}
