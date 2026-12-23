// LNG-05.05 Example 1: people in the museum at the end, and the largest number at any time.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region museum]
    int n;
    cin >> n;
    long long inside = 0, most = 0;
    for (int i = 0; i < n; i++) {
        long long change;
        cin >> change;                      // positive: came in, negative: went out
        inside += change;
        if (inside > most) most = inside;
    }
    cout << inside << " " << most << "\n";
    // [endregion]
}
