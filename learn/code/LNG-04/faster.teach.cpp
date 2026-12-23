// LNG-04.06 Example 2: which of two runners had the higher average speed?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region faster]
    int t;
    cin >> t;
    while (t--) {
        long long m1, s1, m2, s2;
        cin >> m1 >> s1 >> m2 >> s2;
        long long first = m1 * s2, second = m2 * s1;   // both speeds, multiplied by s1 · s2
        if (first > second) cout << "FIRST\n";
        else if (first < second) cout << "SECOND\n";
        else cout << "SAME\n";
    }
    // [endregion]
}
