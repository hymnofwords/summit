// LNG-06.03 Falling through on purpose: a launch countdown that starts at the given number.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region countdown]
    int from;
    cin >> from;
    switch (from) {
        case 3:
            cout << "three\n";
            [[fallthrough]];           // on purpose: go on with the next case
        case 2:
            cout << "two\n";
            [[fallthrough]];
        case 1:
            cout << "one\n";
            [[fallthrough]];
        case 0:
            cout << "go!\n";
            break;
        default:
            cout << "start at 3 or less\n";
    }
    // [endregion]
}
