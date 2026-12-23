// LNG-08.05 Example 2 (brute): builds each row string explicitly from top/middle/bottom cases.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int H, W; cin >> H >> W;
    for (int r = 0; r < H; r++) {
        if (r == 0 || r == H - 1) cout << string(W, '#') << "\n";
        else if (W == 1) cout << "#\n";
        else cout << "#" << string(W - 2, '.') << "#\n";
    }
}
