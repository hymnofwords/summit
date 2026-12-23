// LNG-06.01 Separate ifs instead of else if: every test that is true prints. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region twice]
    int w;
    cin >> w;
    if (w <= 2000) {
        cout << "4.50\n";
    }
    if (w <= 10000) {
        cout << "7.90\n";
    }
    if (w <= 30000) {
        cout << "15.00\n";
    } else {
        cout << "REFUSED\n";
    }
    // [endregion]
}
