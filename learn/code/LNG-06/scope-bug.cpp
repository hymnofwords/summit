// LNG-06.01 A variable made inside a block does not exist after the block. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int w;
    cin >> w;
    // [region bug]
    if (w <= 2000) {
        int cents = 450;
    } else {
        int cents = 790;
    }
    cout << cents << "\n";
    // [endregion]
}
