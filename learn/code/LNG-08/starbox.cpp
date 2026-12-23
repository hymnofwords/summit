// LNG-08.01: right triangle printed with nested row/col loops.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region tri]
    int rows = 4;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c <= r; c++) {     // row r prints r + 1 stars
            cout << '*';
        }
        cout << '\n';
    }
    // [endregion]
}
