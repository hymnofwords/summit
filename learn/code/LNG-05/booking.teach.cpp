// LNG-05.07 Example 1: do two bookings [a, b) and [c, d) of one room collide?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region booking]
    int t;
    cin >> t;
    while (t--) {
        long long a, b, c, d;                   // from a to b, and from c to d
        cin >> a >> b >> c >> d;
        bool apart = b <= c || d <= a;          // one ends before the other begins
        cout << (apart ? "OK" : "COLLISION") << "\n";
    }
    // [endregion]
}
