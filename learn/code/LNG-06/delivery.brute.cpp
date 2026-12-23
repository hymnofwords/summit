// LNG-06.05 Check: the 12-cell table written out by hand: price band x member x express.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t, mem, ex; cin >> t >> mem >> ex;
    int band = t < 3000 ? 0 : t < 5000 ? 1 : 2;
    int table[3][2][2] = {{{495, 1295}, {495, 1295}},    // under 30 euros
                          {{495, 1295}, {0, 800}},       // 30 to 49.99
                          {{0, 800}, {0, 800}}};         // 50 or more
    cout << table[band][mem][ex] << "\n";
}
