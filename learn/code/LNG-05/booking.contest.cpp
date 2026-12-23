// LNG-05.07 Example 1 with the opposite condition.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region booking]
    int t;
    cin >> t;
    while (t--) {
        long long a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << (a < d && c < b ? "COLLISION" : "OK") << "\n";
    }
    // [endregion]
}
