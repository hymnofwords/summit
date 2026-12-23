// LNG-05.08 Example 2: every hour both tanks give half of their water (rounded down) to the other at the same moment.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tanks]
    long long a, b;
    int hours;
    cin >> a >> b >> hours;
    while (hours--) {
        long long fromA = a / 2, fromB = b / 2;     // both from the old values
        a += fromB - fromA;
        b += fromA - fromB;
    }
    cout << a << " " << b << "\n";
    // [endregion]
}
