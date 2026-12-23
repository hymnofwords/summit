// LNG-06.02 Example 2, contest version: turn each date into one number yyyymmdd and compare once.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region dates]
    int d1, m1, y1, d2, m2, y2;
    cin >> d1 >> m1 >> y1 >> d2 >> m2 >> y2;
    int k1 = y1 * 10000 + m1 * 100 + d1, k2 = y2 * 10000 + m2 * 100 + d2;
    if (k1 < k2) cout << "earlier\n";
    else if (k1 > k2) cout << "later\n";
    else cout << "same\n";
    // [endregion]
}
