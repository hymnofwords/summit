// LNG-06.01 Story: the same limits, asked from the widest class first. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int w;
    cin >> w;
    if (w <= 30000) {
        cout << "15.00\n";
    } else if (w <= 10000) {
        cout << "7.90\n";
    } else if (w <= 2000) {
        cout << "4.50\n";
    } else {
        cout << "REFUSED\n";
    }
    // [endregion]
}
